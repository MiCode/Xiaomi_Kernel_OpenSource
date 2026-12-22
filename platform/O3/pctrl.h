/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for pctrl
 *
 */

#ifndef __PCTRL_REGIF_H__
#define __PCTRL_REGIF_H__

#define PCTRL_VERSION                                      0x0000
#define PCTRL_TIMER_NS_EN                                  0x0010
#define PCTRL_TIMER_NS_EN_TIMER_NS_EN_SHIFT                                                                0
#define PCTRL_TIMER_NS_EN_TIMER_NS_EN_MASK                                                                 0x000000ff
#define PCTRL_TIMER_NS_PAUSE                               0x0014
#define PCTRL_TIMER_NS_PAUSE_PERI_TIMER_NS_1_PAUSE_SHIFT                                                   0
#define PCTRL_TIMER_NS_PAUSE_PERI_TIMER_NS_1_PAUSE_MASK                                                    0x00000001
#define PCTRL_TIMER_NS_PAUSE_PERI_TIMER_NS_2_PAUSE_SHIFT                                                   1
#define PCTRL_TIMER_NS_PAUSE_PERI_TIMER_NS_2_PAUSE_MASK                                                    0x00000002
#define PCTRL_TIMER_NS_PAUSE_PERI_TIMER_NS_3_PAUSE_SHIFT                                                   2
#define PCTRL_TIMER_NS_PAUSE_PERI_TIMER_NS_3_PAUSE_MASK                                                    0x00000004
#define PCTRL_TIMER_NS_PAUSE_PERI_TIMER_NS_4_PAUSE_SHIFT                                                   3
#define PCTRL_TIMER_NS_PAUSE_PERI_TIMER_NS_4_PAUSE_MASK                                                    0x00000008
#define PCTRL_WDT_NS_PAUSE                                 0x0018
#define PCTRL_WDT_NS_PAUSE_PERI_WDT0_PAUSE_SHIFT                                                           0
#define PCTRL_WDT_NS_PAUSE_PERI_WDT0_PAUSE_MASK                                                            0x00000001
#define PCTRL_WDT_NS_PAUSE_PERI_WDT1_PAUSE_SHIFT                                                           1
#define PCTRL_WDT_NS_PAUSE_PERI_WDT1_PAUSE_MASK                                                            0x00000002
#define PCTRL_PERI_DMA0_LP_DEBUG_0                         0x0100
#define PCTRL_PERI_DMA0_LP_DEBUG_1                         0x0104
#define PCTRL_PERI_DMA0_LP_DEBUG_2                         0x0108
#define PCTRL_PERI_DMA0_LP_DEBUG_3                         0x010c
#define PCTRL_PERI_DMA0_LP_DEBUG_4                         0x0110
#define PCTRL_PERI_DMA0_LP_DEBUG_5                         0x0114
#define PCTRL_PERI_DMA0_LP_DEBUG_6                         0x0118
#define PCTRL_PERI_DMA0_LP_DEBUG_7                         0x011c
#define PCTRL_PERI_DMA0_LP_DEBUG_8                         0x0120
#define PCTRL_PERI_DMA1_LP_DEBUG_0                         0x0124
#define PCTRL_PERI_DMA1_LP_DEBUG_1                         0x0128
#define PCTRL_PERI_DMA1_LP_DEBUG_2                         0x012c
#define PCTRL_PERI_DMA1_LP_DEBUG_3                         0x0130
#define PCTRL_PERI_DMA1_LP_DEBUG_4                         0x0134
#define PCTRL_PERI_DMA1_LP_DEBUG_5                         0x0138
#define PCTRL_PERI_DMA1_LP_DEBUG_6                         0x013c
#define PCTRL_PERI_DMA1_LP_DEBUG_7                         0x0140
#define PCTRL_PERI_DMA1_LP_DEBUG_8                         0x0144
#define PCTRL_PERI_DMA1_LP_DEBUG_8_PERI_DMA1_LP_DEBUG8_SHIFT                                               0
#define PCTRL_PERI_DMA1_LP_DEBUG_8_PERI_DMA1_LP_DEBUG8_MASK                                                0x0000003f
#define PCTRL_PERI_DMA0_DEBUG_CH_NUM_I                     0x0148
#define PCTRL_PERI_DMA0_DEBUG_CH_NUM_I_PERI_DMA0_DEBUG_CH_NUM_I_SHIFT                                      0
#define PCTRL_PERI_DMA0_DEBUG_CH_NUM_I_PERI_DMA0_DEBUG_CH_NUM_I_MASK                                       0x0000001f
#define PCTRL_PERI_DMA1_DEBUG_CH_NUM_I                     0x014c
#define PCTRL_PERI_DMA1_DEBUG_CH_NUM_I_PERI_DMA1_DEBUG_CH_NUM_I_SHIFT                                      0
#define PCTRL_PERI_DMA1_DEBUG_CH_NUM_I_PERI_DMA1_DEBUG_CH_NUM_I_MASK                                       0x0000001f
#define PCTRL_IDLE_FLAG_PERFSTAT_TCUBIST                   0x0200
#define PCTRL_IDLE_FLAG_PERFSTAT_TCUBIST_IDLE_FLAG_PERFSTAT_TCUBIST_SHIFT                                  0
#define PCTRL_IDLE_FLAG_PERFSTAT_TCUBIST_IDLE_FLAG_PERFSTAT_TCUBIST_MASK                                   0x00000001
#define PCTRL_IDLE_FLAG_PERFSTAT_XRCP                      0x0204
#define PCTRL_IDLE_FLAG_PERFSTAT_XRCP_IDLE_FLAG_PERFSTAT_XRCP_SHIFT                                        0
#define PCTRL_IDLE_FLAG_PERFSTAT_XRCP_IDLE_FLAG_PERFSTAT_XRCP_MASK                                         0x00000001
#define PCTRL_IDLE_FLAG_PERFSTAT_CPU                       0x0208
#define PCTRL_IDLE_FLAG_PERFSTAT_CPU_IDLE_FLAG_PERFSTAT_CPU_SHIFT                                          0
#define PCTRL_IDLE_FLAG_PERFSTAT_CPU_IDLE_FLAG_PERFSTAT_CPU_MASK                                           0x00000001
#define PCTRL_PERI_TIMER_NS_RAW_INTR_ST                    0x0300
#define PCTRL_PERI_TIMER_NS_RAW_INTR_ST_PERI_TIMER_NS_RAW_INTR_ST_SHIFT                                    0
#define PCTRL_PERI_TIMER_NS_RAW_INTR_ST_PERI_TIMER_NS_RAW_INTR_ST_MASK                                     0x000000ff
#define PCTRL_PERI_TIMER_S_RAW_INTR_ST                     0x0304
#define PCTRL_PERI_TIMER_S_RAW_INTR_ST_PERI_TIMER_S_RAW_INTR_ST_SHIFT                                      0
#define PCTRL_PERI_TIMER_S_RAW_INTR_ST_PERI_TIMER_S_RAW_INTR_ST_MASK                                       0x000000ff
#define PCTRL_PERI_TIMER_NS_MASK_INTR_ST                   0x0308
#define PCTRL_PERI_TIMER_NS_MASK_INTR_ST_PERI_TIMER_NS_MASK_INTR_ST_SHIFT                                  0
#define PCTRL_PERI_TIMER_NS_MASK_INTR_ST_PERI_TIMER_NS_MASK_INTR_ST_MASK                                   0x000000ff
#define PCTRL_PERI_TIMER_S_MASK_INTR_ST                    0x030c
#define PCTRL_PERI_TIMER_S_MASK_INTR_ST_PERI_TIMER_S_MASK_INTR_ST_SHIFT                                    0
#define PCTRL_PERI_TIMER_S_MASK_INTR_ST_PERI_TIMER_S_MASK_INTR_ST_MASK                                     0x000000ff
#define PCTRL_PERI_WDT_NS_RAW_INTR_ST                      0x0310
#define PCTRL_PERI_WDT_NS_RAW_INTR_ST_PERI_WDT_NS_RAW_INTR_ST_SHIFT                                        0
#define PCTRL_PERI_WDT_NS_RAW_INTR_ST_PERI_WDT_NS_RAW_INTR_ST_MASK                                         0x00000003
#define PCTRL_PERI_WDT_NS_MASK_INTR_ST                     0x0314
#define PCTRL_PERI_WDT_NS_MASK_INTR_ST_PERI_WDT_NS_MASK_INTR_ST_SHIFT                                      0
#define PCTRL_PERI_WDT_NS_MASK_INTR_ST_PERI_WDT_NS_MASK_INTR_ST_MASK                                       0x00000003
#define PCTRL_PERI_WDT_S_RAW_INTR_ST                       0x0318
#define PCTRL_PERI_WDT_S_RAW_INTR_ST_PERI_WDT_S_RAW_INTR_ST_SHIFT                                          0
#define PCTRL_PERI_WDT_S_RAW_INTR_ST_PERI_WDT_S_RAW_INTR_ST_MASK                                           0x00000003
#define PCTRL_PERI_WDT_S_MASK_INTR_ST                      0x031c
#define PCTRL_PERI_WDT_S_MASK_INTR_ST_PERI_WDT_S_MASK_INTR_ST_SHIFT                                        0
#define PCTRL_PERI_WDT_S_MASK_INTR_ST_PERI_WDT_S_MASK_INTR_ST_MASK                                         0x00000003
#define PCTRL_PERI_UART_NS_RAW_INTR_ST                     0x0320
#define PCTRL_PERI_UART_NS_RAW_INTR_ST_PERI_UART_NS_RAW_INTR_ST_SHIFT                                      0
#define PCTRL_PERI_UART_NS_RAW_INTR_ST_PERI_UART_NS_RAW_INTR_ST_MASK                                       0x0000000f
#define PCTRL_PERI_UART_NS_MASK_INTR_ST                    0x0324
#define PCTRL_PERI_UART_NS_MASK_INTR_ST_PERI_UART_NS_MASK_INTR_ST_SHIFT                                    0
#define PCTRL_PERI_UART_NS_MASK_INTR_ST_PERI_UART_NS_MASK_INTR_ST_MASK                                     0x0000000f
#define PCTRL_IPC0_S_RAW_INTR_ST                           0x0328
#define PCTRL_IPC0_S_MASK_INTR_ST                          0x032c
#define PCTRL_IPC1_NS_RAW_INTR_ST                          0x0330
#define PCTRL_IPC1_NS_MASK_INTR_ST                         0x0334
#define PCTRL_IPC2_NS_RAW_INTR_ST                          0x0338
#define PCTRL_IPC2_NS_MASK_INTR_ST                         0x033c
#define PCTRL_IPC3_NS_RAW_INTR_ST                          0x0340
#define PCTRL_IPC3_NS_MASK_INTR_ST                         0x0344
#define PCTRL_PAXC0_GPU_CUB_NO_PENDING                     0x0400
#define PCTRL_PAXC0_GPU_CUB_NO_PENDING_PAXC0_GPU_CUB_NO_PENDING_SHIFT                                      0
#define PCTRL_PAXC0_GPU_CUB_NO_PENDING_PAXC0_GPU_CUB_NO_PENDING_MASK                                       0x00000001
#define PCTRL_PAXC1_GPU_CUB_NO_PENDING                     0x0404
#define PCTRL_PAXC1_GPU_CUB_NO_PENDING_PAXC1_GPU_CUB_NO_PENDING_SHIFT                                      0
#define PCTRL_PAXC1_GPU_CUB_NO_PENDING_PAXC1_GPU_CUB_NO_PENDING_MASK                                       0x00000001
#define PCTRL_PAXC2_GPU_CUB_NO_PENDING                     0x0408
#define PCTRL_PAXC2_GPU_CUB_NO_PENDING_PAXC2_GPU_CUB_NO_PENDING_SHIFT                                      0
#define PCTRL_PAXC2_GPU_CUB_NO_PENDING_PAXC2_GPU_CUB_NO_PENDING_MASK                                       0x00000001
#define PCTRL_PAXC3_GPU_CUB_NO_PENDING                     0x040c
#define PCTRL_PAXC3_GPU_CUB_NO_PENDING_PAXC3_GPU_CUB_NO_PENDING_SHIFT                                      0
#define PCTRL_PAXC3_GPU_CUB_NO_PENDING_PAXC3_GPU_CUB_NO_PENDING_MASK                                       0x00000001
#define PCTRL_PAXC_TCU_GPU_CUB_NO_PENDING                  0x0410
#define PCTRL_PAXC_TCU_GPU_CUB_NO_PENDING_PAXC_TCU_GPU_CUB_NO_PENDING_SHIFT                                0
#define PCTRL_PAXC_TCU_GPU_CUB_NO_PENDING_PAXC_TCU_GPU_CUB_NO_PENDING_MASK                                 0x00000001
#define PCTRL_PAXC0_DISP_CUB_NO_PENDING                    0x0414
#define PCTRL_PAXC0_DISP_CUB_NO_PENDING_PAXC0_DISP_CUB_NO_PENDING_SHIFT                                    0
#define PCTRL_PAXC0_DISP_CUB_NO_PENDING_PAXC0_DISP_CUB_NO_PENDING_MASK                                     0x00000001
#define PCTRL_PAXC1_DISP_CUB_NO_PENDING                    0x0418
#define PCTRL_PAXC1_DISP_CUB_NO_PENDING_PAXC1_DISP_CUB_NO_PENDING_SHIFT                                    0
#define PCTRL_PAXC1_DISP_CUB_NO_PENDING_PAXC1_DISP_CUB_NO_PENDING_MASK                                     0x00000001
#define PCTRL_PAXC_M1UB_NO_PENDING                         0x041c
#define PCTRL_PAXC_M1UB_NO_PENDING_PAXC_M1UB_NO_PENDING_SHIFT                                              0
#define PCTRL_PAXC_M1UB_NO_PENDING_PAXC_M1UB_NO_PENDING_MASK                                               0x00000001
#define PCTRL_PAXC0_M2UB_NO_PENDING                        0x0420
#define PCTRL_PAXC0_M2UB_NO_PENDING_PAXC0_M2UB_NO_PENDING_SHIFT                                            0
#define PCTRL_PAXC0_M2UB_NO_PENDING_PAXC0_M2UB_NO_PENDING_MASK                                             0x00000001
#define PCTRL_PAXC1_M2UB_NO_PENDING                        0x0424
#define PCTRL_PAXC1_M2UB_NO_PENDING_PAXC1_M2UB_NO_PENDING_SHIFT                                            0
#define PCTRL_PAXC1_M2UB_NO_PENDING_PAXC1_M2UB_NO_PENDING_MASK                                             0x00000001
#define PCTRL_PAXC_SYSCUB_TOP_NO_PENDING                   0x0428
#define PCTRL_PAXC_SYSCUB_TOP_NO_PENDING_PAXC_SYSCUB_TOP_NO_PENDING_SHIFT                                  0
#define PCTRL_PAXC_SYSCUB_TOP_NO_PENDING_PAXC_SYSCUB_TOP_NO_PENDING_MASK                                   0x00000001
#define PCTRL_NPUCUB_PAXC_NO_PENDING                       0x042c
#define PCTRL_NPUCUB_PAXC_NO_PENDING_NPUCUB_PAXC_NO_PENDING_SHIFT                                          0
#define PCTRL_NPUCUB_PAXC_NO_PENDING_NPUCUB_PAXC_NO_PENDING_MASK                                           0x00000001
#define PCTRL_USA_RD_NOPENDING_0                           0x0430
#define PCTRL_USA_RD_NOPENDING_0_USA_RD_NOPENDING_0_SHIFT                                                  0
#define PCTRL_USA_RD_NOPENDING_0_USA_RD_NOPENDING_0_MASK                                                   0x00000001
#define PCTRL_USA_RD_NOPENDING_1                           0x0434
#define PCTRL_USA_RD_NOPENDING_1_USA_RD_NOPENDING_1_SHIFT                                                  0
#define PCTRL_USA_RD_NOPENDING_1_USA_RD_NOPENDING_1_MASK                                                   0x00000001
#define PCTRL_USA_RD_NOPENDING_2                           0x0438
#define PCTRL_USA_RD_NOPENDING_2_USA_RD_NOPENDING_2_SHIFT                                                  0
#define PCTRL_USA_RD_NOPENDING_2_USA_RD_NOPENDING_2_MASK                                                   0x00000001
#define PCTRL_USA_RD_NOPENDING_3                           0x043c
#define PCTRL_USA_RD_NOPENDING_3_USA_RD_NOPENDING_3_SHIFT                                                  0
#define PCTRL_USA_RD_NOPENDING_3_USA_RD_NOPENDING_3_MASK                                                   0x00000001
#define PCTRL_USA_WR_NOPENDING_0                           0x0440
#define PCTRL_USA_WR_NOPENDING_0_USA_WR_NOPENDING_0_SHIFT                                                  0
#define PCTRL_USA_WR_NOPENDING_0_USA_WR_NOPENDING_0_MASK                                                   0x00000001
#define PCTRL_USA_WR_NOPENDING_1                           0x0444
#define PCTRL_USA_WR_NOPENDING_1_USA_WR_NOPENDING_1_SHIFT                                                  0
#define PCTRL_USA_WR_NOPENDING_1_USA_WR_NOPENDING_1_MASK                                                   0x00000001
#define PCTRL_USA_WR_NOPENDING_2                           0x0448
#define PCTRL_USA_WR_NOPENDING_2_USA_WR_NOPENDING_2_SHIFT                                                  0
#define PCTRL_USA_WR_NOPENDING_2_USA_WR_NOPENDING_2_MASK                                                   0x00000001
#define PCTRL_USA_WR_NOPENDING_3                           0x044c
#define PCTRL_USA_WR_NOPENDING_3_USA_WR_NOPENDING_3_SHIFT                                                  0
#define PCTRL_USA_WR_NOPENDING_3_USA_WR_NOPENDING_3_MASK                                                   0x00000001
#define PCTRL_IPC_GT_BYPASS                                0x1000
#define PCTRL_IPC_GT_BYPASS_IPC0_GT_BYPASS_SHIFT                                                           0
#define PCTRL_IPC_GT_BYPASS_IPC0_GT_BYPASS_MASK                                                            0x00000001
#define PCTRL_IPC_GT_BYPASS_IPC1_GT_BYPASS_SHIFT                                                           1
#define PCTRL_IPC_GT_BYPASS_IPC1_GT_BYPASS_MASK                                                            0x00000002
#define PCTRL_IPC_GT_BYPASS_IPC2_GT_BYPASS_SHIFT                                                           2
#define PCTRL_IPC_GT_BYPASS_IPC2_GT_BYPASS_MASK                                                            0x00000004
#define PCTRL_IPC_GT_BYPASS_IPC3_GT_BYPASS_SHIFT                                                           3
#define PCTRL_IPC_GT_BYPASS_IPC3_GT_BYPASS_MASK                                                            0x00000008
#define PCTRL_UART0_DEBUG                                  0x1004
#define PCTRL_UART1_DEBUG                                  0x1008
#define PCTRL_UART2_DEBUG                                  0x100c
#define PCTRL_UART3_DEBUG                                  0x1010
#define PCTRL_UART4_DEBUG                                  0x1014
#define PCTRL_UART5_DEBUG                                  0x1018
#define PCTRL_UART6_DEBUG                                  0x101c
#define PCTRL_UART7_DEBUG                                  0x1020
#define PCTRL_UART15_DEBUG                                 0x1024
#define PCTRL_I2C0_DEBUG                                   0x1028
#define PCTRL_I2C0_DEBUG_I2C0_DEBUG_SHIFT                                                                  0
#define PCTRL_I2C0_DEBUG_I2C0_DEBUG_MASK                                                                   0x003fffff
#define PCTRL_I2C1_DEBUG                                   0x102c
#define PCTRL_I2C1_DEBUG_I2C1_DEBUG_SHIFT                                                                  0
#define PCTRL_I2C1_DEBUG_I2C1_DEBUG_MASK                                                                   0x003fffff
#define PCTRL_I2C2_DEBUG                                   0x1030
#define PCTRL_I2C2_DEBUG_I2C2_DEBUG_SHIFT                                                                  0
#define PCTRL_I2C2_DEBUG_I2C2_DEBUG_MASK                                                                   0x003fffff
#define PCTRL_I2C3_DEBUG                                   0x1034
#define PCTRL_I2C3_DEBUG_I2C3_DEBUG_SHIFT                                                                  0
#define PCTRL_I2C3_DEBUG_I2C3_DEBUG_MASK                                                                   0x003fffff
#define PCTRL_I2C4_DEBUG                                   0x1038
#define PCTRL_I2C4_DEBUG_I2C4_DEBUG_SHIFT                                                                  0
#define PCTRL_I2C4_DEBUG_I2C4_DEBUG_MASK                                                                   0x003fffff
#define PCTRL_I2C5_DEBUG                                   0x103c
#define PCTRL_I2C5_DEBUG_I2C5_DEBUG_SHIFT                                                                  0
#define PCTRL_I2C5_DEBUG_I2C5_DEBUG_MASK                                                                   0x003fffff
#define PCTRL_I2C6_DEBUG                                   0x1040
#define PCTRL_I2C6_DEBUG_I2C6_DEBUG_SHIFT                                                                  0
#define PCTRL_I2C6_DEBUG_I2C6_DEBUG_MASK                                                                   0x003fffff
#define PCTRL_I2C7_DEBUG                                   0x1044
#define PCTRL_I2C7_DEBUG_I2C7_DEBUG_SHIFT                                                                  0
#define PCTRL_I2C7_DEBUG_I2C7_DEBUG_MASK                                                                   0x003fffff
#define PCTRL_I2C8_DEBUG                                   0x1048
#define PCTRL_I2C8_DEBUG_I2C8_DEBUG_SHIFT                                                                  0
#define PCTRL_I2C8_DEBUG_I2C8_DEBUG_MASK                                                                   0x003fffff
#define PCTRL_I2C9_DEBUG                                   0x104c
#define PCTRL_I2C9_DEBUG_I2C9_DEBUG_SHIFT                                                                  0
#define PCTRL_I2C9_DEBUG_I2C9_DEBUG_MASK                                                                   0x003fffff
#define PCTRL_I2C10_DEBUG                                  0x1050
#define PCTRL_I2C10_DEBUG_I2C10_DEBUG_SHIFT                                                                0
#define PCTRL_I2C10_DEBUG_I2C10_DEBUG_MASK                                                                 0x003fffff
#define PCTRL_I2C11_DEBUG                                  0x1054
#define PCTRL_I2C11_DEBUG_I2C11_DEBUG_SHIFT                                                                0
#define PCTRL_I2C11_DEBUG_I2C11_DEBUG_MASK                                                                 0x003fffff
#define PCTRL_I2C12_DEBUG                                  0x1058
#define PCTRL_I2C12_DEBUG_I2C12_DEBUG_SHIFT                                                                0
#define PCTRL_I2C12_DEBUG_I2C12_DEBUG_MASK                                                                 0x003fffff
#define PCTRL_I2C13_DEBUG                                  0x105c
#define PCTRL_I2C13_DEBUG_I2C13_DEBUG_SHIFT                                                                0
#define PCTRL_I2C13_DEBUG_I2C13_DEBUG_MASK                                                                 0x003fffff
#define PCTRL_I2C14_DEBUG                                  0x1060
#define PCTRL_I2C14_DEBUG_I2C14_DEBUG_SHIFT                                                                0
#define PCTRL_I2C14_DEBUG_I2C14_DEBUG_MASK                                                                 0x003fffff
#define PCTRL_I2C15_DEBUG                                  0x1064
#define PCTRL_I2C15_DEBUG_I2C15_DEBUG_SHIFT                                                                0
#define PCTRL_I2C15_DEBUG_I2C15_DEBUG_MASK                                                                 0x003fffff
#define PCTRL_I2C16_DEBUG                                  0x1068
#define PCTRL_I2C16_DEBUG_I2C16_DEBUG_SHIFT                                                                0
#define PCTRL_I2C16_DEBUG_I2C16_DEBUG_MASK                                                                 0x003fffff
#define PCTRL_I2C17_DEBUG                                  0x106c
#define PCTRL_I2C17_DEBUG_I2C17_DEBUG_SHIFT                                                                0
#define PCTRL_I2C17_DEBUG_I2C17_DEBUG_MASK                                                                 0x003fffff
#define PCTRL_I2C18_DEBUG                                  0x1070
#define PCTRL_I2C18_DEBUG_I2C18_DEBUG_SHIFT                                                                0
#define PCTRL_I2C18_DEBUG_I2C18_DEBUG_MASK                                                                 0x003fffff
#define PCTRL_I2C19_DEBUG                                  0x1074
#define PCTRL_I2C19_DEBUG_I2C19_DEBUG_SHIFT                                                                0
#define PCTRL_I2C19_DEBUG_I2C19_DEBUG_MASK                                                                 0x003fffff
#define PCTRL_XRCP_ARPROT_CONFIG                           0x110c
#define PCTRL_XRCP_ARPROT_CONFIG_XRCP_ARPROT_CONFIG_SHIFT                                                  0
#define PCTRL_XRCP_ARPROT_CONFIG_XRCP_ARPROT_CONFIG_MASK                                                   0x00000003
#define PCTRL_XRCP_AWPROT_CONFIG                           0x1110
#define PCTRL_XRCP_AWPROT_CONFIG_XRCP_AWPROT_CONFIG_SHIFT                                                  0
#define PCTRL_XRCP_AWPROT_CONFIG_XRCP_AWPROT_CONFIG_MASK                                                   0x00000003
#define PCTRL_XRCP_ARQOS                                   0x1114
#define PCTRL_XRCP_ARQOS_XRCP_ARQOS_SHIFT                                                                  0
#define PCTRL_XRCP_ARQOS_XRCP_ARQOS_MASK                                                                   0x00000007
#define PCTRL_XRCP_AWQOS                                   0x1118
#define PCTRL_XRCP_AWQOS_XRCP_AWQOS_SHIFT                                                                  0
#define PCTRL_XRCP_AWQOS_XRCP_AWQOS_MASK                                                                   0x00000007
#define PCTRL_PERF_GATE_BYPASS                             0x111c
#define PCTRL_PERF_GATE_BYPASS_PERF_GATE_BYPASS_SHIFT                                                      0
#define PCTRL_PERF_GATE_BYPASS_PERF_GATE_BYPASS_MASK                                                       0x00000001
#define PCTRL_PERFCTRL_AWQOS                               0x1120
#define PCTRL_PERFCTRL_AWQOS_PERFCTRL_AWQOS_SHIFT                                                          0
#define PCTRL_PERFCTRL_AWQOS_PERFCTRL_AWQOS_MASK                                                           0x00000007
#define PCTRL_QOS_CTRL_W_SATCOM                            0x1124
#define PCTRL_QOS_CTRL_W_SATCOM_QOS_CTRL_W_SATCOM_SHIFT                                                    0
#define PCTRL_QOS_CTRL_W_SATCOM_QOS_CTRL_W_SATCOM_MASK                                                     0x00000007
#define PCTRL_QOS_CTRL_R_SATCOM                            0x1128
#define PCTRL_QOS_CTRL_R_SATCOM_QOS_CTRL_R_SATCOM_SHIFT                                                    0
#define PCTRL_QOS_CTRL_R_SATCOM_QOS_CTRL_R_SATCOM_MASK                                                     0x00000007
#define PCTRL_BBIP_IDLE_STATUS                             0x112c
#define PCTRL_BBIP_IDLE_STATUS_BBIP_IDLE_STATUS_SHIFT                                                      0
#define PCTRL_BBIP_IDLE_STATUS_BBIP_IDLE_STATUS_MASK                                                       0x00000001
#define PCTRL_PTP_1PPS_SATCOM_MASK                         0x1130
#define PCTRL_PTP_1PPS_SATCOM_MASK_PTP_1PPS_SATCOM_MASK_SHIFT                                              0
#define PCTRL_PTP_1PPS_SATCOM_MASK_PTP_1PPS_SATCOM_MASK_MASK                                               0x00000001
#define PCTRL_UHA_CFGCMO_EVENT_SYN                         0x1180
#define PCTRL_UHA_CFGCMO_EVENT_SYN_UHA_CFGCMO_EVENT_SYN_SHIFT                                              0
#define PCTRL_UHA_CFGCMO_EVENT_SYN_UHA_CFGCMO_EVENT_SYN_MASK                                               0x00000001
#define PCTRL_UHA_HW_LP_EN                                 0x1184
#define PCTRL_UHA_HW_LP_EN_UHA_DATA_RET_WG0_LP_EN_SHIFT                                                    0
#define PCTRL_UHA_HW_LP_EN_UHA_DATA_RET_WG0_LP_EN_MASK                                                     0x00000001
#define PCTRL_UHA_HW_LP_EN_UHA_DATA_WG1_LP_EN_SHIFT                                                        1
#define PCTRL_UHA_HW_LP_EN_UHA_DATA_WG1_LP_EN_MASK                                                         0x00000002
#define PCTRL_UHA_HW_LP_EN_UHA_DATA_WG2_LP_EN_SHIFT                                                        2
#define PCTRL_UHA_HW_LP_EN_UHA_DATA_WG2_LP_EN_MASK                                                         0x00000004
#define PCTRL_UHA_HW_LP_EN_UHA_DATA_WG3_LP_EN_SHIFT                                                        3
#define PCTRL_UHA_HW_LP_EN_UHA_DATA_WG3_LP_EN_MASK                                                         0x00000008
#define PCTRL_UHA_HW_LP_EN_UHA_TAG_RET_LP_EN_SHIFT                                                         4
#define PCTRL_UHA_HW_LP_EN_UHA_TAG_RET_LP_EN_MASK                                                          0x00000010
#define PCTRL_UHA_RAS_TIMEOUT_ENABLE_I                     0x1188
#define PCTRL_UHA_RAS_TIMEOUT_ENABLE_I_UHA_RAS_TIMEOUT_ENABLE_I_SHIFT                                      0
#define PCTRL_UHA_RAS_TIMEOUT_ENABLE_I_UHA_RAS_TIMEOUT_ENABLE_I_MASK                                       0x00000001
#define PCTRL_UHA0_RAS_TIMEOUT_STATUS_O                    0x118c
#define PCTRL_UHA0_RAS_TIMEOUT_STATUS_O_UHA0_RAS_TIMEOUT_STATUS_O_SHIFT                                    0
#define PCTRL_UHA0_RAS_TIMEOUT_STATUS_O_UHA0_RAS_TIMEOUT_STATUS_O_MASK                                     0x00000001
#define PCTRL_UHA1_RAS_TIMEOUT_STATUS_O                    0x1190
#define PCTRL_UHA1_RAS_TIMEOUT_STATUS_O_UHA1_RAS_TIMEOUT_STATUS_O_SHIFT                                    0
#define PCTRL_UHA1_RAS_TIMEOUT_STATUS_O_UHA1_RAS_TIMEOUT_STATUS_O_MASK                                     0x00000001
#define PCTRL_UHA2_RAS_TIMEOUT_STATUS_O                    0x1194
#define PCTRL_UHA2_RAS_TIMEOUT_STATUS_O_UHA2_RAS_TIMEOUT_STATUS_O_SHIFT                                    0
#define PCTRL_UHA2_RAS_TIMEOUT_STATUS_O_UHA2_RAS_TIMEOUT_STATUS_O_MASK                                     0x00000001
#define PCTRL_UHA3_RAS_TIMEOUT_STATUS_O                    0x1198
#define PCTRL_UHA3_RAS_TIMEOUT_STATUS_O_UHA3_RAS_TIMEOUT_STATUS_O_SHIFT                                    0
#define PCTRL_UHA3_RAS_TIMEOUT_STATUS_O_UHA3_RAS_TIMEOUT_STATUS_O_MASK                                     0x00000001
#define PCTRL_PERF_STAT_LP_CFG                             0x1300
#define PCTRL_PERF_STAT_LP_CFG_PERF_STAT_LP_CFG_SHIFT                                                      0
#define PCTRL_PERF_STAT_LP_CFG_PERF_STAT_LP_CFG_MASK                                                       0x00000001
#define PCTRL_INTR_TO_XCTRL_DDR_MASK_EN_NS                 0x1320
#define PCTRL_INTR_TO_XCTRL_DDR_MASK_EN_NS_INTR_TO_XCTRL_DDR_0_MASK_EN_SHIFT                               0
#define PCTRL_INTR_TO_XCTRL_DDR_MASK_EN_NS_INTR_TO_XCTRL_DDR_0_MASK_EN_MASK                                0x00000001
#define PCTRL_INTR_TO_XCTRL_DDR_MASK_EN_NS_INTR_TO_XCTRL_DDR_1_MASK_EN_SHIFT                               1
#define PCTRL_INTR_TO_XCTRL_DDR_MASK_EN_NS_INTR_TO_XCTRL_DDR_1_MASK_EN_MASK                                0x00000002
#define PCTRL_INTR_TO_XCTRL_DDR_MASK_ST_NS                 0x1324
#define PCTRL_INTR_TO_XCTRL_DDR_MASK_ST_NS_INTR_TO_XCTRL_DDR_0_MASK_STATUS_SHIFT                           0
#define PCTRL_INTR_TO_XCTRL_DDR_MASK_ST_NS_INTR_TO_XCTRL_DDR_0_MASK_STATUS_MASK                            0x00000001
#define PCTRL_INTR_TO_XCTRL_DDR_MASK_ST_NS_INTR_TO_XCTRL_DDR_1_MASK_STATUS_SHIFT                           1
#define PCTRL_INTR_TO_XCTRL_DDR_MASK_ST_NS_INTR_TO_XCTRL_DDR_1_MASK_STATUS_MASK                            0x00000002
#define PCTRL_INTR_TO_XCTRL_DDR_RAW_ST_NS                  0x1328
#define PCTRL_INTR_TO_XCTRL_DDR_RAW_ST_NS_INTR_TO_XCTRL_DDR_0_RAW_STATUS_SHIFT                             0
#define PCTRL_INTR_TO_XCTRL_DDR_RAW_ST_NS_INTR_TO_XCTRL_DDR_0_RAW_STATUS_MASK                              0x00000001
#define PCTRL_INTR_TO_XCTRL_DDR_RAW_ST_NS_INTR_TO_XCTRL_DDR_1_RAW_STATUS_SHIFT                             1
#define PCTRL_INTR_TO_XCTRL_DDR_RAW_ST_NS_INTR_TO_XCTRL_DDR_1_RAW_STATUS_MASK                              0x00000002
#define PCTRL_INTR_TO_ACPU_MASK_EN_NS                      0x132c
#define PCTRL_INTR_TO_ACPU_MASK_EN_NS_INTR_TO_ACPU_112_MASK_EN_SHIFT                                       0
#define PCTRL_INTR_TO_ACPU_MASK_EN_NS_INTR_TO_ACPU_112_MASK_EN_MASK                                        0x00000001
#define PCTRL_INTR_TO_ACPU_MASK_EN_NS_INTR_TO_ACPU_134_MASK_EN_SHIFT                                       1
#define PCTRL_INTR_TO_ACPU_MASK_EN_NS_INTR_TO_ACPU_134_MASK_EN_MASK                                        0x00000002
#define PCTRL_INTR_TO_ACPU_MASK_EN_NS_INTR_TO_ACPU_135_MASK_EN_SHIFT                                       2
#define PCTRL_INTR_TO_ACPU_MASK_EN_NS_INTR_TO_ACPU_135_MASK_EN_MASK                                        0x00000004
#define PCTRL_INTR_TO_ACPU_MASK_EN_NS_INTR_TO_ACPU_113_MASK_EN_SHIFT                                       3
#define PCTRL_INTR_TO_ACPU_MASK_EN_NS_INTR_TO_ACPU_113_MASK_EN_MASK                                        0x00000008
#define PCTRL_INTR_TO_ACPU_MASK_ST_NS                      0x1330
#define PCTRL_INTR_TO_ACPU_MASK_ST_NS_INTR_TO_ACPU_112_MASK_STATUS_SHIFT                                   0
#define PCTRL_INTR_TO_ACPU_MASK_ST_NS_INTR_TO_ACPU_112_MASK_STATUS_MASK                                    0x00000001
#define PCTRL_INTR_TO_ACPU_MASK_ST_NS_INTR_TO_ACPU_134_MASK_STATUS_SHIFT                                   1
#define PCTRL_INTR_TO_ACPU_MASK_ST_NS_INTR_TO_ACPU_134_MASK_STATUS_MASK                                    0x00000002
#define PCTRL_INTR_TO_ACPU_MASK_ST_NS_INTR_TO_ACPU_135_MASK_STATUS_SHIFT                                   2
#define PCTRL_INTR_TO_ACPU_MASK_ST_NS_INTR_TO_ACPU_135_MASK_STATUS_MASK                                    0x00000004
#define PCTRL_INTR_TO_ACPU_MASK_ST_NS_INTR_TO_ACPU_113_MASK_STATUS_SHIFT                                   3
#define PCTRL_INTR_TO_ACPU_MASK_ST_NS_INTR_TO_ACPU_113_MASK_STATUS_MASK                                    0x00000008
#define PCTRL_INTR_TO_ACPU_RAW_ST_NS                       0x1334
#define PCTRL_INTR_TO_ACPU_RAW_ST_NS_INTR_TO_ACPU_112_RAW_STATUS_SHIFT                                     0
#define PCTRL_INTR_TO_ACPU_RAW_ST_NS_INTR_TO_ACPU_112_RAW_STATUS_MASK                                      0x00000001
#define PCTRL_INTR_TO_ACPU_RAW_ST_NS_INTR_TO_ACPU_134_RAW_STATUS_SHIFT                                     1
#define PCTRL_INTR_TO_ACPU_RAW_ST_NS_INTR_TO_ACPU_134_RAW_STATUS_MASK                                      0x00000002
#define PCTRL_INTR_TO_ACPU_RAW_ST_NS_INTR_TO_ACPU_135_RAW_STATUS_SHIFT                                     2
#define PCTRL_INTR_TO_ACPU_RAW_ST_NS_INTR_TO_ACPU_135_RAW_STATUS_MASK                                      0x00000004
#define PCTRL_INTR_TO_ACPU_RAW_ST_NS_INTR_TO_ACPU_113_RAW_STATUS_SHIFT                                     3
#define PCTRL_INTR_TO_ACPU_RAW_ST_NS_INTR_TO_ACPU_113_RAW_STATUS_MASK                                      0x00000008
#define PCTRL_INTR_MERGE_TO_ACPU_500_MASK_EN               0x1338
#define PCTRL_INTR_MERGE_TO_ACPU_500_MASK_EN_INTR_MERGE_TO_ACPU_500_MASK_EN_SHIFT                          0
#define PCTRL_INTR_MERGE_TO_ACPU_500_MASK_EN_INTR_MERGE_TO_ACPU_500_MASK_EN_MASK                           0x0000000f
#define PCTRL_INTR_MERGE_TO_ACPU_500_MASK_STATUS           0x133c
#define PCTRL_INTR_MERGE_TO_ACPU_500_MASK_STATUS_INTR_MERGE_TO_ACPU_500_MASK_STATUS_SHIFT                  0
#define PCTRL_INTR_MERGE_TO_ACPU_500_MASK_STATUS_INTR_MERGE_TO_ACPU_500_MASK_STATUS_MASK                   0x0000000f
#define PCTRL_INTR_MERGE_TO_ACPU_500_RAW_STATUS            0x1340
#define PCTRL_INTR_MERGE_TO_ACPU_500_RAW_STATUS_INTR_MERGE_TO_ACPU_500_RAW_STATUS_SHIFT                    0
#define PCTRL_INTR_MERGE_TO_ACPU_500_RAW_STATUS_INTR_MERGE_TO_ACPU_500_RAW_STATUS_MASK                     0x0000000f
#define PCTRL_INTR_MERGE_TO_ACPU_501_MASK_EN               0x1344
#define PCTRL_INTR_MERGE_TO_ACPU_501_MASK_EN_INTR_MERGE_TO_ACPU_501_MASK_EN_SHIFT                          0
#define PCTRL_INTR_MERGE_TO_ACPU_501_MASK_EN_INTR_MERGE_TO_ACPU_501_MASK_EN_MASK                           0x0000000f
#define PCTRL_INTR_MERGE_TO_ACPU_501_MASK_STATUS           0x1348
#define PCTRL_INTR_MERGE_TO_ACPU_501_MASK_STATUS_INTR_MERGE_TO_ACPU_501_MASK_STATUS_SHIFT                  0
#define PCTRL_INTR_MERGE_TO_ACPU_501_MASK_STATUS_INTR_MERGE_TO_ACPU_501_MASK_STATUS_MASK                   0x0000000f
#define PCTRL_INTR_MERGE_TO_ACPU_501_RAW_STATUS            0x134c
#define PCTRL_INTR_MERGE_TO_ACPU_501_RAW_STATUS_INTR_MERGE_TO_ACPU_501_RAW_STATUS_SHIFT                    0
#define PCTRL_INTR_MERGE_TO_ACPU_501_RAW_STATUS_INTR_MERGE_TO_ACPU_501_RAW_STATUS_MASK                     0x0000000f
#define PCTRL_INTR_MERGE_TO_ACPU_502_MASK_EN_L             0x1350
#define PCTRL_INTR_MERGE_TO_ACPU_502_MASK_EN_L_INTR_MERGE_TO_ACPU_502_MASK_EN_L_SHIFT                      0
#define PCTRL_INTR_MERGE_TO_ACPU_502_MASK_EN_L_INTR_MERGE_TO_ACPU_502_MASK_EN_L_MASK                       0x0000ffff
#define PCTRL_INTR_MERGE_TO_ACPU_502_MASK_EN_H             0x1354
#define PCTRL_INTR_MERGE_TO_ACPU_502_MASK_EN_H_INTR_MERGE_TO_ACPU_502_MASK_EN_H_SHIFT                      0
#define PCTRL_INTR_MERGE_TO_ACPU_502_MASK_EN_H_INTR_MERGE_TO_ACPU_502_MASK_EN_H_MASK                       0x0000007f
#define PCTRL_INTR_MERGE_TO_ACPU_502_RAW_STATUS            0x1358
#define PCTRL_INTR_MERGE_TO_ACPU_502_RAW_STATUS_INTR_MERGE_TO_ACPU_502_RAW_STATUS_SHIFT                    0
#define PCTRL_INTR_MERGE_TO_ACPU_502_RAW_STATUS_INTR_MERGE_TO_ACPU_502_RAW_STATUS_MASK                     0x007fffff
#define PCTRL_INTR_MERGE_TO_ACPU_502_MASK_STATUS           0x135c
#define PCTRL_INTR_MERGE_TO_ACPU_502_MASK_STATUS_INTR_MERGE_TO_ACPU_502_MASK_STATUS_SHIFT                  0
#define PCTRL_INTR_MERGE_TO_ACPU_502_MASK_STATUS_INTR_MERGE_TO_ACPU_502_MASK_STATUS_MASK                   0x007fffff
#define PCTRL_INTR_MERGE_TO_ACPU_504_MASK_EN               0x1360
#define PCTRL_INTR_MERGE_TO_ACPU_504_MASK_EN_INTR_MERGE_TO_ACPU_504_MASK_EN_SHIFT                          0
#define PCTRL_INTR_MERGE_TO_ACPU_504_MASK_EN_INTR_MERGE_TO_ACPU_504_MASK_EN_MASK                           0x0000007f
#define PCTRL_INTR_MERGE_TO_ACPU_504_MASK_STATUS           0x1364
#define PCTRL_INTR_MERGE_TO_ACPU_504_MASK_STATUS_INTR_MERGE_TO_ACPU_504_MASK_STATUS_SHIFT                  0
#define PCTRL_INTR_MERGE_TO_ACPU_504_MASK_STATUS_INTR_MERGE_TO_ACPU_504_MASK_STATUS_MASK                   0x0000007f
#define PCTRL_INTR_MERGE_TO_ACPU_504_RAW_STATUS            0x1368
#define PCTRL_INTR_MERGE_TO_ACPU_504_RAW_STATUS_INTR_MERGE_TO_ACPU_504_RAW_STATUS_SHIFT                    0
#define PCTRL_INTR_MERGE_TO_ACPU_504_RAW_STATUS_INTR_MERGE_TO_ACPU_504_RAW_STATUS_MASK                     0x0000007f
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_104_MASK_EN          0x136c
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_104_MASK_EN_INTR_MERGE_TO_XCTRL_CPU_104_MASK_EN_SHIFT                0
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_104_MASK_EN_INTR_MERGE_TO_XCTRL_CPU_104_MASK_EN_MASK                 0x00000007
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_104_MASK_STATUS      0x1370
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_104_MASK_STATUS_INTR_MERGE_TO_XCTRL_CPU_104_MASK_STATUS_SHIFT        0
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_104_MASK_STATUS_INTR_MERGE_TO_XCTRL_CPU_104_MASK_STATUS_MASK         0x00000007
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_104_RAW_STATUS       0x1374
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_104_RAW_STATUS_INTR_MERGE_TO_XCTRL_CPU_104_RAW_STATUS_SHIFT          0
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_104_RAW_STATUS_INTR_MERGE_TO_XCTRL_CPU_104_RAW_STATUS_MASK           0x00000007
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_237_MASK_EN          0x1378
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_237_MASK_EN_INTR_MERGE_TO_XCTRL_CPU_237_MASK_EN_SHIFT                0
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_237_MASK_EN_INTR_MERGE_TO_XCTRL_CPU_237_MASK_EN_MASK                 0x00000003
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_237_MASK_STATUS      0x137c
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_237_MASK_STATUS_INTR_MERGE_TO_XCTRL_CPU_237_MASK_STATUS_SHIFT        0
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_237_MASK_STATUS_INTR_MERGE_TO_XCTRL_CPU_237_MASK_STATUS_MASK         0x00000003
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_237_RAW_STATUS       0x1380
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_237_RAW_STATUS_INTR_MERGE_TO_XCTRL_CPU_237_RAW_STATUS_SHIFT          0
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_237_RAW_STATUS_INTR_MERGE_TO_XCTRL_CPU_237_RAW_STATUS_MASK           0x00000003
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_109_MASK_EN          0x1384
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_109_MASK_EN_INTR_MERGE_TO_XCTRL_CPU_109_MASK_EN_SHIFT                0
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_109_MASK_EN_INTR_MERGE_TO_XCTRL_CPU_109_MASK_EN_MASK                 0x0000000f
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_109_MASK_STATUS      0x1388
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_109_MASK_STATUS_INTR_MERGE_TO_XCTRL_CPU_109_MASK_STATUS_SHIFT        0
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_109_MASK_STATUS_INTR_MERGE_TO_XCTRL_CPU_109_MASK_STATUS_MASK         0x0000000f
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_109_RAW_STATUS       0x138c
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_109_RAW_STATUS_INTR_MERGE_TO_XCTRL_CPU_109_RAW_STATUS_SHIFT          0
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_109_RAW_STATUS_INTR_MERGE_TO_XCTRL_CPU_109_RAW_STATUS_MASK           0x0000000f
#define PCTRL_INTR_MERGE_TO_ACPU_782_MASK_EN               0x1390
#define PCTRL_INTR_MERGE_TO_ACPU_782_MASK_EN_INTR_MERGE_TO_ACPU_782_MASK_EN_SHIFT                          0
#define PCTRL_INTR_MERGE_TO_ACPU_782_MASK_EN_INTR_MERGE_TO_ACPU_782_MASK_EN_MASK                           0x000001ff
#define PCTRL_INTR_MERGE_TO_ACPU_782_MASK_STATUS           0x1394
#define PCTRL_INTR_MERGE_TO_ACPU_782_MASK_STATUS_INTR_MERGE_TO_ACPU_782_MASK_STATUS_SHIFT                  0
#define PCTRL_INTR_MERGE_TO_ACPU_782_MASK_STATUS_INTR_MERGE_TO_ACPU_782_MASK_STATUS_MASK                   0x000001ff
#define PCTRL_INTR_MERGE_TO_ACPU_782_RAW_STATUS            0x1398
#define PCTRL_INTR_MERGE_TO_ACPU_782_RAW_STATUS_INTR_MERGE_TO_ACPU_782_RAW_STATUS_SHIFT                    0
#define PCTRL_INTR_MERGE_TO_ACPU_782_RAW_STATUS_INTR_MERGE_TO_ACPU_782_RAW_STATUS_MASK                     0x000001ff
#define PCTRL_INTR_MERGE_TO_ACPU_786_MASK_EN               0x139c
#define PCTRL_INTR_MERGE_TO_ACPU_786_MASK_EN_INTR_MERGE_TO_ACPU_786_MASK_EN_SHIFT                          0
#define PCTRL_INTR_MERGE_TO_ACPU_786_MASK_EN_INTR_MERGE_TO_ACPU_786_MASK_EN_MASK                           0x0000003f
#define PCTRL_INTR_MERGE_TO_ACPU_786_RAW_STATUS            0x13a0
#define PCTRL_INTR_MERGE_TO_ACPU_786_RAW_STATUS_INTR_MERGE_TO_ACPU_786_RAW_STATUS_SHIFT                    0
#define PCTRL_INTR_MERGE_TO_ACPU_786_RAW_STATUS_INTR_MERGE_TO_ACPU_786_RAW_STATUS_MASK                     0x0000003f
#define PCTRL_INTR_MERGE_TO_ACPU_786_MASK_STATUS           0x13a4
#define PCTRL_INTR_MERGE_TO_ACPU_786_MASK_STATUS_INTR_MERGE_TO_ACPU_786_MASK_STATUS_SHIFT                  0
#define PCTRL_INTR_MERGE_TO_ACPU_786_MASK_STATUS_INTR_MERGE_TO_ACPU_786_MASK_STATUS_MASK                   0x0000003f
#define PCTRL_INTR_MERGE_TO_ACPU_787_MASK_EN               0x13a8
#define PCTRL_INTR_MERGE_TO_ACPU_787_MASK_EN_INTR_MERGE_TO_ACPU_787_MASK_EN_SHIFT                          0
#define PCTRL_INTR_MERGE_TO_ACPU_787_MASK_EN_INTR_MERGE_TO_ACPU_787_MASK_EN_MASK                           0x0000000f
#define PCTRL_INTR_MERGE_TO_ACPU_787_RAW_STATUS            0x13ac
#define PCTRL_INTR_MERGE_TO_ACPU_787_RAW_STATUS_INTR_MERGE_TO_ACPU_787_RAW_STATUS_SHIFT                    0
#define PCTRL_INTR_MERGE_TO_ACPU_787_RAW_STATUS_INTR_MERGE_TO_ACPU_787_RAW_STATUS_MASK                     0x0000000f
#define PCTRL_INTR_MERGE_TO_ACPU_787_MASK_STATUS           0x13b0
#define PCTRL_INTR_MERGE_TO_ACPU_787_MASK_STATUS_INTR_MERGE_TO_ACPU_787_MASK_STATUS_SHIFT                  0
#define PCTRL_INTR_MERGE_TO_ACPU_787_MASK_STATUS_INTR_MERGE_TO_ACPU_787_MASK_STATUS_MASK                   0x0000000f
#define PCTRL_TCU_BIST_AXI4MUX_SEL                         0x13d0
#define PCTRL_TCU_BIST_AXI4MUX_SEL_TCU_BIST_AXI4MUX_SEL_SHIFT                                              0
#define PCTRL_TCU_BIST_AXI4MUX_SEL_TCU_BIST_AXI4MUX_SEL_MASK                                               0x00000001
#define PCTRL_SYSDATA_BIST_AXI4MUX_SEL                     0x13d4
#define PCTRL_SYSDATA_BIST_AXI4MUX_SEL_SYSDATA_BIST_AXI4MUX_SEL_SHIFT                                      0
#define PCTRL_SYSDATA_BIST_AXI4MUX_SEL_SYSDATA_BIST_AXI4MUX_SEL_MASK                                       0x00000001
#define PCTRL_BROADCAST_SYSMEM_SEL                         0x1404
#define PCTRL_BROADCAST_SYSMEM_SEL_BROADCAST_SYSMEM_SEL_SHIFT                                              0
#define PCTRL_BROADCAST_SYSMEM_SEL_BROADCAST_SYSMEM_SEL_MASK                                               0x0000000f
#define PCTRL_BROADCAST_MR_PMPU_SEL                        0x1408
#define PCTRL_BROADCAST_MR_PMPU_SEL_BROADCAST_MR_PMPU_SEL_SHIFT                                            0
#define PCTRL_BROADCAST_MR_PMPU_SEL_BROADCAST_MR_PMPU_SEL_MASK                                             0x0000000f
#define PCTRL_CPU_NOC_PDOM_REQ                             0x140c
#define PCTRL_CPU_NOC_PDOM_REQ_CPU_NOC_PDOM_SYS_IDLEREQ_SHIFT                                              0
#define PCTRL_CPU_NOC_PDOM_REQ_CPU_NOC_PDOM_SYS_IDLEREQ_MASK                                               0x00000001
#define PCTRL_CPU_NOC_PDOM_IDLE                            0x1410
#define PCTRL_CPU_NOC_PDOM_IDLE_CPU_NOC_PDOM_SYS_IDLEACK_SHIFT                                             0
#define PCTRL_CPU_NOC_PDOM_IDLE_CPU_NOC_PDOM_SYS_IDLEACK_MASK                                              0x00000001
#define PCTRL_CPU_NOC_PDOM_IDLE_CPU_NOC_PDOM_SYS_IDLE_SHIFT                                                1
#define PCTRL_CPU_NOC_PDOM_IDLE_CPU_NOC_PDOM_SYS_IDLE_MASK                                                 0x00000002
#define PCTRL_NOC_TIMEOUT_EN                               0x1414
#define PCTRL_NOC_TIMEOUT_EN_XRSE_NOC_TIMEOUT_EN_SHIFT                                                     0
#define PCTRL_NOC_TIMEOUT_EN_XRSE_NOC_TIMEOUT_EN_MASK                                                      0x00000001
#define PCTRL_NOC_TIMEOUT_EN_HSS1_NOC_TIMEOUT_EN_SHIFT                                                     1
#define PCTRL_NOC_TIMEOUT_EN_HSS1_NOC_TIMEOUT_EN_MASK                                                      0x00000002
#define PCTRL_NOC_TIMEOUT_EN_HSS2_NOC_TIMEOUT_EN_SHIFT                                                     2
#define PCTRL_NOC_TIMEOUT_EN_HSS2_NOC_TIMEOUT_EN_MASK                                                      0x00000004
#define PCTRL_NOC_TIMEOUT_EN_CPU_NOC_TIMEOUT_EN_SHIFT                                                      3
#define PCTRL_NOC_TIMEOUT_EN_CPU_NOC_TIMEOUT_EN_MASK                                                       0x00000008
#define PCTRL_NOC_TIMEOUT_EN_GPUCFG_NOC_TIMEOUT_EN_SHIFT                                                   4
#define PCTRL_NOC_TIMEOUT_EN_GPUCFG_NOC_TIMEOUT_EN_MASK                                                    0x00000010
#define PCTRL_NOC_TIMEOUT_EN_DMA_NOC_TIMEOUT_EN_SHIFT                                                      5
#define PCTRL_NOC_TIMEOUT_EN_DMA_NOC_TIMEOUT_EN_MASK                                                       0x00000020
#define PCTRL_NOC_TIMEOUT_EN_SYS0_NOC_TIMEOUT_EN_SHIFT                                                     6
#define PCTRL_NOC_TIMEOUT_EN_SYS0_NOC_TIMEOUT_EN_MASK                                                      0x00000040
#define PCTRL_NOC_TIMEOUT_EN_SYS1_NOC_TIMEOUT_EN_SHIFT                                                     7
#define PCTRL_NOC_TIMEOUT_EN_SYS1_NOC_TIMEOUT_EN_MASK                                                      0x00000080
#define PCTRL_NOC_TIMEOUT_EN_SYSDATA_NOC_TIMEOUT_EN_SHIFT                                                  8
#define PCTRL_NOC_TIMEOUT_EN_SYSDATA_NOC_TIMEOUT_EN_MASK                                                   0x00000100
#define PCTRL_NOC_TIMEOUT_EN_SYSCFG_NOC_TIMEOUT_EN_SHIFT                                                   9
#define PCTRL_NOC_TIMEOUT_EN_SYSCFG_NOC_TIMEOUT_EN_MASK                                                    0x00000200
#define PCTRL_NOC_TIMEOUT_EN_BROADCAST_NOC_TIMEOUT_EN_SHIFT                                                10
#define PCTRL_NOC_TIMEOUT_EN_BROADCAST_NOC_TIMEOUT_EN_MASK                                                 0x00000400
#define PCTRL_NOC_TIMEOUT_EN_HSS2_SUB_NOC_TIMEOUT_EN_SHIFT                                                 11
#define PCTRL_NOC_TIMEOUT_EN_HSS2_SUB_NOC_TIMEOUT_EN_MASK                                                  0x00000800
#define PCTRL_MEDIA_NOC_TIMEOUT_EN                         0x1418
#define PCTRL_MEDIA_NOC_TIMEOUT_EN_NPU_NOC_TIMEOUT_EN_SHIFT                                                0
#define PCTRL_MEDIA_NOC_TIMEOUT_EN_NPU_NOC_TIMEOUT_EN_MASK                                                 0x00000001
#define PCTRL_MEDIA_NOC_TIMEOUT_EN_NPUCFG_NOC_TIMEOUT_EN_SHIFT                                             1
#define PCTRL_MEDIA_NOC_TIMEOUT_EN_NPUCFG_NOC_TIMEOUT_EN_MASK                                              0x00000002
#define PCTRL_MEDIA_NOC_TIMEOUT_EN_DPU_NOC_TIMEOUT_EN_SHIFT                                                2
#define PCTRL_MEDIA_NOC_TIMEOUT_EN_DPU_NOC_TIMEOUT_EN_MASK                                                 0x00000004
#define PCTRL_MEDIA_NOC_TIMEOUT_EN_MEDIA1_NOC_TIMEOUT_EN_SHIFT                                             3
#define PCTRL_MEDIA_NOC_TIMEOUT_EN_MEDIA1_NOC_TIMEOUT_EN_MASK                                              0x00000008
#define PCTRL_MEDIA_NOC_TIMEOUT_EN_ISP_NOC_TIMEOUT_EN_SHIFT                                                4
#define PCTRL_MEDIA_NOC_TIMEOUT_EN_ISP_NOC_TIMEOUT_EN_MASK                                                 0x00000010
#define PCTRL_MEDIA_NOC_TIMEOUT_EN_MEDIA2_NOC_TIMEOUT_EN_SHIFT                                             5
#define PCTRL_MEDIA_NOC_TIMEOUT_EN_MEDIA2_NOC_TIMEOUT_EN_MASK                                              0x00000020
#define PCTRL_MEDIA_NOC_TIMEOUT_EN_ISP_MCU_NOC_TIMEOUT_EN_SHIFT                                            6
#define PCTRL_MEDIA_NOC_TIMEOUT_EN_ISP_MCU_NOC_TIMEOUT_EN_MASK                                             0x00000040
#define PCTRL_MEDIA_NOC_TIMEOUT_EN_VENC_NOC_TIMEOUT_EN_SHIFT                                               7
#define PCTRL_MEDIA_NOC_TIMEOUT_EN_VENC_NOC_TIMEOUT_EN_MASK                                                0x00000080
#define PCTRL_HSS1_NOC_PORT_TIMEOUT                        0x141c
#define PCTRL_HSS1_NOC_PORT_TIMEOUT_HSS1_DCDR_CFG_TIMEOUT_SHIFT                                            0
#define PCTRL_HSS1_NOC_PORT_TIMEOUT_HSS1_DCDR_CFG_TIMEOUT_MASK                                             0x00000001
#define PCTRL_HSS1_NOC_PORT_TIMEOUT_HSS1_NOC_SERVICE_TIMEOUT_SHIFT                                         1
#define PCTRL_HSS1_NOC_PORT_TIMEOUT_HSS1_NOC_SERVICE_TIMEOUT_MASK                                          0x00000002
#define PCTRL_HSS1_NOC_PORT_TIMEOUT_HSS1_SYS0_CFG_TIMEOUT_SHIFT                                            2
#define PCTRL_HSS1_NOC_PORT_TIMEOUT_HSS1_SYS0_CFG_TIMEOUT_MASK                                             0x00000004
#define PCTRL_HSS1_NOC_PORT_TIMEOUT_HSS1_SYS0_DATA_TIMEOUT_SHIFT                                           3
#define PCTRL_HSS1_NOC_PORT_TIMEOUT_HSS1_SYS0_DATA_TIMEOUT_MASK                                            0x00000008
#define PCTRL_HSS1_NOC_PORT_TIMEOUT_HSS1_SYS0_RT_TIMEOUT_SHIFT                                             4
#define PCTRL_HSS1_NOC_PORT_TIMEOUT_HSS1_SYS0_RT_TIMEOUT_MASK                                              0x00000010
#define PCTRL_HSS1_NOC_PORT_TIMEOUT_HSS1_USB_CFG_TIMEOUT_SHIFT                                             5
#define PCTRL_HSS1_NOC_PORT_TIMEOUT_HSS1_USB_CFG_TIMEOUT_MASK                                              0x00000020
#define PCTRL_HSS2_NOC_PORT_TIMEOUT                        0x1420
#define PCTRL_HSS2_NOC_PORT_TIMEOUT_HSS2_DCDR_CFG_TIMEOUT_SHIFT                                            0
#define PCTRL_HSS2_NOC_PORT_TIMEOUT_HSS2_DCDR_CFG_TIMEOUT_MASK                                             0x00000001
#define PCTRL_HSS2_NOC_PORT_TIMEOUT_HSS2_NOC_SERVICE_TIMEOUT_SHIFT                                         1
#define PCTRL_HSS2_NOC_PORT_TIMEOUT_HSS2_NOC_SERVICE_TIMEOUT_MASK                                          0x00000002
#define PCTRL_HSS2_NOC_PORT_TIMEOUT_HSS2_PCIE0_CFG_TIMEOUT_SHIFT                                           2
#define PCTRL_HSS2_NOC_PORT_TIMEOUT_HSS2_PCIE0_CFG_TIMEOUT_MASK                                            0x00000004
#define PCTRL_HSS2_NOC_PORT_TIMEOUT_HSS2_PCIE1_CFG_TIMEOUT_SHIFT                                           3
#define PCTRL_HSS2_NOC_PORT_TIMEOUT_HSS2_PCIE1_CFG_TIMEOUT_MASK                                            0x00000008
#define PCTRL_HSS2_NOC_PORT_TIMEOUT_HSS2_PCIE2_CFG_TIMEOUT_SHIFT                                           4
#define PCTRL_HSS2_NOC_PORT_TIMEOUT_HSS2_PCIE2_CFG_TIMEOUT_MASK                                            0x00000010
#define PCTRL_HSS2_NOC_PORT_TIMEOUT_HSS2_PCIE3_CFG_TIMEOUT_SHIFT                                           5
#define PCTRL_HSS2_NOC_PORT_TIMEOUT_HSS2_PCIE3_CFG_TIMEOUT_MASK                                            0x00000020
#define PCTRL_HSS2_NOC_PORT_TIMEOUT_HSS2_SDIO_CFG_TIMEOUT_SHIFT                                            6
#define PCTRL_HSS2_NOC_PORT_TIMEOUT_HSS2_SDIO_CFG_TIMEOUT_MASK                                             0x00000040
#define PCTRL_HSS2_NOC_PORT_TIMEOUT_HSS2_SYS1_CFG_TIMEOUT_SHIFT                                            7
#define PCTRL_HSS2_NOC_PORT_TIMEOUT_HSS2_SYS1_CFG_TIMEOUT_MASK                                             0x00000080
#define PCTRL_HSS2_NOC_PORT_TIMEOUT_HSS2_SYS1_DATA_TIMEOUT_SHIFT                                           8
#define PCTRL_HSS2_NOC_PORT_TIMEOUT_HSS2_SYS1_DATA_TIMEOUT_MASK                                            0x00000100
#define PCTRL_HSS2_NOC_PORT_TIMEOUT_HSS2_SYS1_RT_TIMEOUT_SHIFT                                             9
#define PCTRL_HSS2_NOC_PORT_TIMEOUT_HSS2_SYS1_RT_TIMEOUT_MASK                                              0x00000200
#define PCTRL_HSS2_SUB_NOC_PORT_TIMEOUT                    0x1424
#define PCTRL_HSS2_SUB_NOC_PORT_TIMEOUT_HSS2_DCDRSUB_CFG_TIMEOUT_SHIFT                                     0
#define PCTRL_HSS2_SUB_NOC_PORT_TIMEOUT_HSS2_DCDRSUB_CFG_TIMEOUT_MASK                                      0x00000001
#define PCTRL_HSS2_SUB_NOC_PORT_TIMEOUT_HSS2_PCIE4_CFG_TIMEOUT_SHIFT                                       1
#define PCTRL_HSS2_SUB_NOC_PORT_TIMEOUT_HSS2_PCIE4_CFG_TIMEOUT_MASK                                        0x00000002
#define PCTRL_HSS2_SUB_NOC_PORT_TIMEOUT_HSS2SUB_NOC_SERVICE_TIMEOUT_SHIFT                                  2
#define PCTRL_HSS2_SUB_NOC_PORT_TIMEOUT_HSS2SUB_NOC_SERVICE_TIMEOUT_MASK                                   0x00000004
#define PCTRL_XRSE_NOC_PORT_TIMEOUT                        0x1428
#define PCTRL_XRSE_NOC_PORT_TIMEOUT_XRSE_DCDR0_TIMEOUT_SHIFT                                               0
#define PCTRL_XRSE_NOC_PORT_TIMEOUT_XRSE_DCDR0_TIMEOUT_MASK                                                0x00000001
#define PCTRL_XRSE_NOC_PORT_TIMEOUT_XRSE_DCDR1_TIMEOUT_SHIFT                                               1
#define PCTRL_XRSE_NOC_PORT_TIMEOUT_XRSE_DCDR1_TIMEOUT_MASK                                                0x00000002
#define PCTRL_XRSE_NOC_PORT_TIMEOUT_XRSE_DCDR2_TIMEOUT_SHIFT                                               2
#define PCTRL_XRSE_NOC_PORT_TIMEOUT_XRSE_DCDR2_TIMEOUT_MASK                                                0x00000004
#define PCTRL_XRSE_NOC_PORT_TIMEOUT_XRSE_E100UB_TIMEOUT_SHIFT                                              3
#define PCTRL_XRSE_NOC_PORT_TIMEOUT_XRSE_E100UB_TIMEOUT_MASK                                               0x00000008
#define PCTRL_XRSE_NOC_PORT_TIMEOUT_XRSE_E100ACE_TIMEOUT_SHIFT                                             4
#define PCTRL_XRSE_NOC_PORT_TIMEOUT_XRSE_E100ACE_TIMEOUT_MASK                                              0x00000010
#define PCTRL_XRSE_NOC_PORT_TIMEOUT_XRSE_LPISAO_TIMEOUT_SHIFT                                              5
#define PCTRL_XRSE_NOC_PORT_TIMEOUT_XRSE_LPISAO_TIMEOUT_MASK                                               0x00000020
#define PCTRL_XRSE_NOC_PORT_TIMEOUT_XRSE_NOC_SERVICE_TIMEOUT_SHIFT                                         6
#define PCTRL_XRSE_NOC_PORT_TIMEOUT_XRSE_NOC_SERVICE_TIMEOUT_MASK                                          0x00000040
#define PCTRL_XRSE_NOC_PORT_TIMEOUT_XRSE_SYS0CFG_TIMEOUT_SHIFT                                             7
#define PCTRL_XRSE_NOC_PORT_TIMEOUT_XRSE_SYS0CFG_TIMEOUT_MASK                                              0x00000080
#define PCTRL_XRSE_NOC_PORT_TIMEOUT_XRSE_SYS0DATA_TIMEOUT_SHIFT                                            8
#define PCTRL_XRSE_NOC_PORT_TIMEOUT_XRSE_SYS0DATA_TIMEOUT_MASK                                             0x00000100
#define PCTRL_CPU_NOC_PORT_TIMEOUT                         0x142c
#define PCTRL_CPU_NOC_PORT_TIMEOUT_CPU_CRG_TIMEOUT_SHIFT                                                   0
#define PCTRL_CPU_NOC_PORT_TIMEOUT_CPU_CRG_TIMEOUT_MASK                                                    0x00000001
#define PCTRL_CPU_NOC_PORT_TIMEOUT_CPU_GICCFG_TIMEOUT_SHIFT                                                1
#define PCTRL_CPU_NOC_PORT_TIMEOUT_CPU_GICCFG_TIMEOUT_MASK                                                 0x00000002
#define PCTRL_CPU_NOC_PORT_TIMEOUT_CPU_M3BUSCFG_TIMEOUT_SHIFT                                              2
#define PCTRL_CPU_NOC_PORT_TIMEOUT_CPU_M3BUSCFG_TIMEOUT_MASK                                               0x00000004
#define PCTRL_CPU_NOC_PORT_TIMEOUT_CPU_NOC_SERVICE_TIMEOUT_SHIFT                                           3
#define PCTRL_CPU_NOC_PORT_TIMEOUT_CPU_NOC_SERVICE_TIMEOUT_MASK                                            0x00000008
#define PCTRL_CPU_NOC_PORT_TIMEOUT_CPU_SYSCFG_TIMEOUT_SHIFT                                                4
#define PCTRL_CPU_NOC_PORT_TIMEOUT_CPU_SYSCFG_TIMEOUT_MASK                                                 0x00000010
#define PCTRL_CPU_NOC_PORT_TIMEOUT_CPU_SYSDATA_TIMEOUT_SHIFT                                               5
#define PCTRL_CPU_NOC_PORT_TIMEOUT_CPU_SYSDATA_TIMEOUT_MASK                                                0x00000020
#define PCTRL_CPU_NOC_PORT_TIMEOUT_CPU_UTILITY_TIMEOUT_SHIFT                                               6
#define PCTRL_CPU_NOC_PORT_TIMEOUT_CPU_UTILITY_TIMEOUT_MASK                                                0x00000040
#define PCTRL_GPUCFG_NOC_PORT_TIMEOUT                      0x1430
#define PCTRL_GPUCFG_NOC_PORT_TIMEOUT_GPU_MAGNI_TIMEOUT_SHIFT                                              0
#define PCTRL_GPUCFG_NOC_PORT_TIMEOUT_GPU_MAGNI_TIMEOUT_MASK                                               0x00000001
#define PCTRL_GPUCFG_NOC_PORT_TIMEOUT_GPUCFG_NOC_SERVICE_TIMEOUT_SHIFT                                     1
#define PCTRL_GPUCFG_NOC_PORT_TIMEOUT_GPUCFG_NOC_SERVICE_TIMEOUT_MASK                                      0x00000002
#define PCTRL_GPUCFG_NOC_PORT_TIMEOUT_GPU_SUBCHIP_TIMEOUT_SHIFT                                            2
#define PCTRL_GPUCFG_NOC_PORT_TIMEOUT_GPU_SUBCHIP_TIMEOUT_MASK                                             0x00000004
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT                   0x1434
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_DDRCFG_P0_TGT_TIMEOUT_SHIFT                             0
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_DDRCFG_P0_TGT_TIMEOUT_MASK                              0x00000001
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_DDRCFG_P1_TGT_TIMEOUT_SHIFT                             1
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_DDRCFG_P1_TGT_TIMEOUT_MASK                              0x00000002
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_DDRCFG_P2_TGT_TIMEOUT_SHIFT                             2
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_DDRCFG_P2_TGT_TIMEOUT_MASK                              0x00000004
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_DDRCFG_P3_TGT_TIMEOUT_SHIFT                             3
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_DDRCFG_P3_TGT_TIMEOUT_MASK                              0x00000008
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_SYSCUB_P0_TGT_TIMEOUT_SHIFT                             4
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_SYSCUB_P0_TGT_TIMEOUT_MASK                              0x00000010
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_SYSCUB_P1_TGT_TIMEOUT_SHIFT                             5
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_SYSCUB_P1_TGT_TIMEOUT_MASK                              0x00000020
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_SYSCUB_P2_TGT_TIMEOUT_SHIFT                             6
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_SYSCUB_P2_TGT_TIMEOUT_MASK                              0x00000040
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_SYSCUB_P3_TGT_TIMEOUT_SHIFT                             7
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_SYSCUB_P3_TGT_TIMEOUT_MASK                              0x00000080
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_SYSMEM_P0_TGT_TIMEOUT_SHIFT                             8
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_SYSMEM_P0_TGT_TIMEOUT_MASK                              0x00000100
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_SYSMEM_P1_TGT_TIMEOUT_SHIFT                             9
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_SYSMEM_P1_TGT_TIMEOUT_MASK                              0x00000200
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_SYSMEM_P2_TGT_TIMEOUT_SHIFT                             10
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_SYSMEM_P2_TGT_TIMEOUT_MASK                              0x00000400
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_SYSMEM_P3_TGT_TIMEOUT_SHIFT                             11
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_SYSMEM_P3_TGT_TIMEOUT_MASK                              0x00000800
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_USA_SEC_P0_TGT_TIMEOUT_SHIFT                            12
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_USA_SEC_P0_TGT_TIMEOUT_MASK                             0x00001000
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_USA_SEC_P1_TGT_TIMEOUT_SHIFT                            13
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_USA_SEC_P1_TGT_TIMEOUT_MASK                             0x00002000
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_USA_SEC_P2_TGT_TIMEOUT_SHIFT                            14
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_USA_SEC_P2_TGT_TIMEOUT_MASK                             0x00004000
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_USA_SEC_P3_TGT_TIMEOUT_SHIFT                            15
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_USA_SEC_P3_TGT_TIMEOUT_MASK                             0x00008000
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_SERVICE_TGT_TIMEOUT_SHIFT                           16
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_SERVICE_TGT_TIMEOUT_MASK                            0x00010000
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_TIMEOUT_RESERVE0_SHIFT                              17
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_TIMEOUT_RESERVE0_MASK                               0x00020000
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_TIMEOUT_RESERVE1_SHIFT                              18
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_TIMEOUT_RESERVE1_MASK                               0x00040000
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_TIMEOUT_RESERVE2_SHIFT                              19
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_TIMEOUT_RESERVE2_MASK                               0x00080000
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_TIMEOUT_RESERVE3_SHIFT                              20
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_TIMEOUT_RESERVE3_MASK                               0x00100000
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_TIMEOUT_RESERVE4_SHIFT                              21
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_TIMEOUT_RESERVE4_MASK                               0x00200000
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_TIMEOUT_RESERVE5_SHIFT                              22
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_TIMEOUT_RESERVE5_MASK                               0x00400000
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_TIMEOUT_RESERVE6_SHIFT                              23
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_TIMEOUT_RESERVE6_MASK                               0x00800000
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_TIMEOUT_RESERVE7_SHIFT                              24
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_TIMEOUT_RESERVE7_MASK                               0x01000000
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_TIMEOUT_RESERVE8_SHIFT                              25
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_TIMEOUT_RESERVE8_MASK                               0x02000000
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_TIMEOUT_RESERVE9_SHIFT                              26
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_TIMEOUT_RESERVE9_MASK                               0x04000000
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_TIMEOUT_RESERVE10_SHIFT                             27
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_TIMEOUT_RESERVE10_MASK                              0x08000000
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_TIMEOUT_RESERVE11_SHIFT                             28
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_TIMEOUT_RESERVE11_MASK                              0x10000000
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_TIMEOUT_RESERVE12_SHIFT                             29
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_TIMEOUT_RESERVE12_MASK                              0x20000000
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_TIMEOUT_RESERVE13_SHIFT                             30
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_TIMEOUT_RESERVE13_MASK                              0x40000000
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_TIMEOUT_RESERVE14_SHIFT                             31
#define PCTRL_BROADCAST_NOC_PORT_TIMEOUT_BROADCAST_NOC_TIMEOUT_RESERVE14_MASK                              0x80000000
#define PCTRL_DMA_NOC_PORT_TIMEOUT                         0x1438
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_PERIDMA_APB4_32_TGT_TIMEOUT_SHIFT                                   0
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_PERIDMA_APB4_32_TGT_TIMEOUT_MASK                                    0x00000001
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_SYSCFG_AXI4_64_TGT_TIMEOUT_SHIFT                                    1
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_SYSCFG_AXI4_64_TGT_TIMEOUT_MASK                                     0x00000002
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_SYSDATA_AXI4_128_TGT_TIMEOUT_SHIFT                                  2
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_SYSDATA_AXI4_128_TGT_TIMEOUT_MASK                                   0x00000004
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_XRCC_APB4_32_TGT_TIMEOUT_SHIFT                                      3
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_XRCC_APB4_32_TGT_TIMEOUT_MASK                                       0x00000008
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_SERVICE_TGT_TIMEOUT_SHIFT                                       4
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_SERVICE_TGT_TIMEOUT_MASK                                        0x00000010
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE0_SHIFT                                          5
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE0_MASK                                           0x00000020
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE1_SHIFT                                          6
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE1_MASK                                           0x00000040
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE2_SHIFT                                          7
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE2_MASK                                           0x00000080
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE3_SHIFT                                          8
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE3_MASK                                           0x00000100
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE4_SHIFT                                          9
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE4_MASK                                           0x00000200
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE5_SHIFT                                          10
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE5_MASK                                           0x00000400
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE6_SHIFT                                          11
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE6_MASK                                           0x00000800
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE7_SHIFT                                          12
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE7_MASK                                           0x00001000
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE8_SHIFT                                          13
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE8_MASK                                           0x00002000
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE9_SHIFT                                          14
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE9_MASK                                           0x00004000
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE10_SHIFT                                         15
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE10_MASK                                          0x00008000
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE11_SHIFT                                         16
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE11_MASK                                          0x00010000
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE12_SHIFT                                         17
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE12_MASK                                          0x00020000
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE13_SHIFT                                         18
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE13_MASK                                          0x00040000
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE14_SHIFT                                         19
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE14_MASK                                          0x00080000
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE15_SHIFT                                         20
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE15_MASK                                          0x00100000
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE16_SHIFT                                         21
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE16_MASK                                          0x00200000
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE17_SHIFT                                         22
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE17_MASK                                          0x00400000
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE18_SHIFT                                         23
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE18_MASK                                          0x00800000
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE19_SHIFT                                         24
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE19_MASK                                          0x01000000
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE20_SHIFT                                         25
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE20_MASK                                          0x02000000
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE21_SHIFT                                         26
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE21_MASK                                          0x04000000
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE22_SHIFT                                         27
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE22_MASK                                          0x08000000
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE23_SHIFT                                         28
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE23_MASK                                          0x10000000
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE24_SHIFT                                         29
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE24_MASK                                          0x20000000
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE25_SHIFT                                         30
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE25_MASK                                          0x40000000
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE26_SHIFT                                         31
#define PCTRL_DMA_NOC_PORT_TIMEOUT_DMA_NOC_TIMEOUT_RESERVE26_MASK                                          0x80000000
#define PCTRL_SYS0_NOC_PORT_TIMEOUT                        0x143c
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_DSI_CFG_APB4_32_TGT_TIMEOUT_SHIFT                                 0
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_DSI_CFG_APB4_32_TGT_TIMEOUT_MASK                                  0x00000001
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_HSS1_CFG_NSP_32_TGT_TIMEOUT_SHIFT                                 1
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_HSS1_CFG_NSP_32_TGT_TIMEOUT_MASK                                  0x00000002
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_LPIS_CFG_NSP_64_TGT_TIMEOUT_SHIFT                                 2
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_LPIS_CFG_NSP_64_TGT_TIMEOUT_MASK                                  0x00000004
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_SERVICE_TGT_TIMEOUT_SHIFT                                     3
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_SERVICE_TGT_TIMEOUT_MASK                                      0x00000008
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_SYSCFG_NSP_64_TGT_TIMEOUT_SHIFT                                   4
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_SYSCFG_NSP_64_TGT_TIMEOUT_MASK                                    0x00000010
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_SYSDATA_NSP_128_TGT_TIMEOUT_SHIFT                                 5
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_SYSDATA_NSP_128_TGT_TIMEOUT_MASK                                  0x00000020
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_SYSDATA_NSP_64_TGT_TIMEOUT_SHIFT                                  6
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_SYSDATA_NSP_64_TGT_TIMEOUT_MASK                                   0x00000040
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_SYSDATA_RT_NSP_64_TGT_TIMEOUT_SHIFT                               7
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_SYSDATA_RT_NSP_64_TGT_TIMEOUT_MASK                                0x00000080
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_XRSE_CFG_NSP_64_TGT_TIMEOUT_SHIFT                                 8
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_XRSE_CFG_NSP_64_TGT_TIMEOUT_MASK                                  0x00000100
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE0_SHIFT                                        9
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE0_MASK                                         0x00000200
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE1_SHIFT                                        10
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE1_MASK                                         0x00000400
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE2_SHIFT                                        11
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE2_MASK                                         0x00000800
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE3_SHIFT                                        12
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE3_MASK                                         0x00001000
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE4_SHIFT                                        13
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE4_MASK                                         0x00002000
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE5_SHIFT                                        14
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE5_MASK                                         0x00004000
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE6_SHIFT                                        15
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE6_MASK                                         0x00008000
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE7_SHIFT                                        16
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE7_MASK                                         0x00010000
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE8_SHIFT                                        17
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE8_MASK                                         0x00020000
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE9_SHIFT                                        18
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE9_MASK                                         0x00040000
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE10_SHIFT                                       19
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE10_MASK                                        0x00080000
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE11_SHIFT                                       20
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE11_MASK                                        0x00100000
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE12_SHIFT                                       21
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE12_MASK                                        0x00200000
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE13_SHIFT                                       22
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE13_MASK                                        0x00400000
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE14_SHIFT                                       23
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE14_MASK                                        0x00800000
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE15_SHIFT                                       24
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE15_MASK                                        0x01000000
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE16_SHIFT                                       25
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE16_MASK                                        0x02000000
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE17_SHIFT                                       26
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE17_MASK                                        0x04000000
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE18_SHIFT                                       27
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE18_MASK                                        0x08000000
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE19_SHIFT                                       28
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE19_MASK                                        0x10000000
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE20_SHIFT                                       29
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE20_MASK                                        0x20000000
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE21_SHIFT                                       30
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE21_MASK                                        0x40000000
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE22_SHIFT                                       31
#define PCTRL_SYS0_NOC_PORT_TIMEOUT_SYS0_NOC_TIMEOUT_RESERVE22_MASK                                        0x80000000
#define PCTRL_SYS1_NOC_PORT_TIMEOUT                        0x1440
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_HSS2_CFG_NSP_64_TGT_TIMEOUT_SHIFT                                 0
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_HSS2_CFG_NSP_64_TGT_TIMEOUT_MASK                                  0x00000001
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_SERVICE_TGT_TIMEOUT_SHIFT                                     1
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_SERVICE_TGT_TIMEOUT_MASK                                      0x00000002
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_SATELLITE_APB4_32_TGT_TIMEOUT_SHIFT                               2
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_SATELLITE_APB4_32_TGT_TIMEOUT_MASK                                0x00000004
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_SYSCFG_NSP_64_TGT_TIMEOUT_SHIFT                                   3
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_SYSCFG_NSP_64_TGT_TIMEOUT_MASK                                    0x00000008
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_SYSDATA_NSP_128_TGT_TIMEOUT_SHIFT                                 4
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_SYSDATA_NSP_128_TGT_TIMEOUT_MASK                                  0x00000010
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_SYSDATA_RT_NSP_64_TGT_TIMEOUT_SHIFT                               5
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_SYSDATA_RT_NSP_64_TGT_TIMEOUT_MASK                                0x00000020
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_SATELLITE_CFG_AXI4_64_TGT_TIMEOUT_SHIFT                           6
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_SATELLITE_CFG_AXI4_64_TGT_TIMEOUT_MASK                            0x00000040
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE0_SHIFT                                        7
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE0_MASK                                         0x00000080
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE1_SHIFT                                        8
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE1_MASK                                         0x00000100
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE2_SHIFT                                        9
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE2_MASK                                         0x00000200
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE3_SHIFT                                        10
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE3_MASK                                         0x00000400
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE4_SHIFT                                        11
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE4_MASK                                         0x00000800
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE5_SHIFT                                        12
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE5_MASK                                         0x00001000
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE6_SHIFT                                        13
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE6_MASK                                         0x00002000
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE7_SHIFT                                        14
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE7_MASK                                         0x00004000
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE8_SHIFT                                        15
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE8_MASK                                         0x00008000
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE9_SHIFT                                        16
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE9_MASK                                         0x00010000
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE10_SHIFT                                       17
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE10_MASK                                        0x00020000
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE11_SHIFT                                       18
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE11_MASK                                        0x00040000
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE12_SHIFT                                       19
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE12_MASK                                        0x00080000
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE13_SHIFT                                       20
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE13_MASK                                        0x00100000
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE14_SHIFT                                       21
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE14_MASK                                        0x00200000
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE15_SHIFT                                       22
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE15_MASK                                        0x00400000
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE16_SHIFT                                       23
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE16_MASK                                        0x00800000
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE17_SHIFT                                       24
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE17_MASK                                        0x01000000
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE18_SHIFT                                       25
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE18_MASK                                        0x02000000
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE19_SHIFT                                       26
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE19_MASK                                        0x04000000
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE20_SHIFT                                       27
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE20_MASK                                        0x08000000
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE21_SHIFT                                       28
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE21_MASK                                        0x10000000
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE22_SHIFT                                       29
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE22_MASK                                        0x20000000
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE23_SHIFT                                       30
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE23_MASK                                        0x40000000
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE24_SHIFT                                       31
#define PCTRL_SYS1_NOC_PORT_TIMEOUT_SYS1_NOC_TIMEOUT_RESERVE24_MASK                                        0x80000000
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT                     0x1444
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_SYSDATATBU_AXI4_128_TGT_TIMEOUT_SHIFT                       0
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_SYSDATATBU_AXI4_128_TGT_TIMEOUT_MASK                        0x00000001
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_SYSNUB_NRT_AXI4_256_TGT_TIMEOUT_SHIFT                       1
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_SYSNUB_NRT_AXI4_256_TGT_TIMEOUT_MASK                        0x00000002
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_SYSNUB_RT_AXI4_256_TGT_TIMEOUT_SHIFT                        2
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_SYSNUB_RT_AXI4_256_TGT_TIMEOUT_MASK                         0x00000004
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_SERVICE_TGT_TIMEOUT_SHIFT                               3
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_SERVICE_TGT_TIMEOUT_MASK                                0x00000008
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE0_SHIFT                                  4
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE0_MASK                                   0x00000010
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE1_SHIFT                                  5
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE1_MASK                                   0x00000020
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE2_SHIFT                                  6
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE2_MASK                                   0x00000040
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE3_SHIFT                                  7
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE3_MASK                                   0x00000080
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE4_SHIFT                                  8
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE4_MASK                                   0x00000100
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE5_SHIFT                                  9
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE5_MASK                                   0x00000200
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE6_SHIFT                                  10
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE6_MASK                                   0x00000400
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE7_SHIFT                                  11
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE7_MASK                                   0x00000800
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE8_SHIFT                                  12
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE8_MASK                                   0x00001000
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE9_SHIFT                                  13
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE9_MASK                                   0x00002000
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE10_SHIFT                                 14
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE10_MASK                                  0x00004000
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE11_SHIFT                                 15
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE11_MASK                                  0x00008000
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE12_SHIFT                                 16
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE12_MASK                                  0x00010000
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE13_SHIFT                                 17
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE13_MASK                                  0x00020000
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE14_SHIFT                                 18
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE14_MASK                                  0x00040000
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE15_SHIFT                                 19
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE15_MASK                                  0x00080000
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE16_SHIFT                                 20
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE16_MASK                                  0x00100000
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE17_SHIFT                                 21
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE17_MASK                                  0x00200000
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE18_SHIFT                                 22
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE18_MASK                                  0x00400000
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE19_SHIFT                                 23
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE19_MASK                                  0x00800000
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE20_SHIFT                                 24
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE20_MASK                                  0x01000000
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE21_SHIFT                                 25
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE21_MASK                                  0x02000000
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE22_SHIFT                                 26
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE22_MASK                                  0x04000000
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE23_SHIFT                                 27
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE23_MASK                                  0x08000000
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE24_SHIFT                                 28
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE24_MASK                                  0x10000000
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE25_SHIFT                                 29
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE25_MASK                                  0x20000000
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE26_SHIFT                                 30
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE26_MASK                                  0x40000000
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE27_SHIFT                                 31
#define PCTRL_SYSDATA_NOC_PORT_TIMEOUT_SYSDATA_NOC_TIMEOUT_RESERVE27_MASK                                  0x80000000
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT                      0x1448
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_BROADCAST_MRPMPU_TGT_TIMEOUT_SHIFT                            0
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_BROADCAST_MRPMPU_TGT_TIMEOUT_MASK                             0x00000001
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_BROADCAST_UHAUSA_TGT_TIMEOUT_SHIFT                            1
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_BROADCAST_UHAUSA_TGT_TIMEOUT_MASK                             0x00000002
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_CFGSUBSYS_TGT_TIMEOUT_SHIFT                                   2
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_CFGSUBSYS_TGT_TIMEOUT_MASK                                    0x00000004
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_CPU_TGT_TIMEOUT_SHIFT                                         3
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_CPU_TGT_TIMEOUT_MASK                                          0x00000008
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_CSI_TGT_TIMEOUT_SHIFT                                         4
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_CSI_TGT_TIMEOUT_MASK                                          0x00000010
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_DMA_TGT_TIMEOUT_SHIFT                                         5
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_DMA_TGT_TIMEOUT_MASK                                          0x00000020
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_GPU_TGT_TIMEOUT_SHIFT                                         6
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_GPU_TGT_TIMEOUT_MASK                                          0x00000040
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_M1_TGT_TIMEOUT_SHIFT                                          7
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_M1_TGT_TIMEOUT_MASK                                           0x00000080
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_M2_TGT_TIMEOUT_SHIFT                                          8
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_M2_TGT_TIMEOUT_MASK                                           0x00000100
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_PERIMFW_TGT_TIMEOUT_SHIFT                                     9
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_PERIMFW_TGT_TIMEOUT_MASK                                      0x00000200
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_NOC_SERVICE_TGT_TIMEOUT_SHIFT                                 10
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_NOC_SERVICE_TGT_TIMEOUT_MASK                                  0x00000400
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_NPU_TGT_TIMEOUT_SHIFT                                         11
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_NPU_TGT_TIMEOUT_MASK                                          0x00000800
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_PERIDBG_CFG_TGT_TIMEOUT_SHIFT                                 12
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_PERIDBG_CFG_TGT_TIMEOUT_MASK                                  0x00001000
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_PERISMMU_TGT_TIMEOUT_SHIFT                                    13
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_PERISMMU_TGT_TIMEOUT_MASK                                     0x00002000
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_SYS0_TGT_TIMEOUT_SHIFT                                        14
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_SYS0_TGT_TIMEOUT_MASK                                         0x00004000
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_SYS1_TGT_TIMEOUT_SHIFT                                        15
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_SYS1_TGT_TIMEOUT_MASK                                         0x00008000
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_SYSCUB_TGT_TIMEOUT_SHIFT                                      16
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_SYSCUB_TGT_TIMEOUT_MASK                                       0x00010000
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_SYSDATA_TGT_TIMEOUT_SHIFT                                     17
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_SYSDATA_TGT_TIMEOUT_MASK                                      0x00020000
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_XCTRLDDR_TGT_TIMEOUT_SHIFT                                    18
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_XCTRLDDR_TGT_TIMEOUT_MASK                                     0x00040000
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_NOC_TIMEOUT_RESERVE0_SHIFT                                    19
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_NOC_TIMEOUT_RESERVE0_MASK                                     0x00080000
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_NOC_TIMEOUT_RESERVE1_SHIFT                                    20
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_NOC_TIMEOUT_RESERVE1_MASK                                     0x00100000
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_NOC_TIMEOUT_RESERVE2_SHIFT                                    21
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_NOC_TIMEOUT_RESERVE2_MASK                                     0x00200000
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_NOC_TIMEOUT_RESERVE3_SHIFT                                    22
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_NOC_TIMEOUT_RESERVE3_MASK                                     0x00400000
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_NOC_TIMEOUT_RESERVE4_SHIFT                                    23
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_NOC_TIMEOUT_RESERVE4_MASK                                     0x00800000
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_NOC_TIMEOUT_RESERVE5_SHIFT                                    24
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_NOC_TIMEOUT_RESERVE5_MASK                                     0x01000000
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_NOC_TIMEOUT_RESERVE6_SHIFT                                    25
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_NOC_TIMEOUT_RESERVE6_MASK                                     0x02000000
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_NOC_TIMEOUT_RESERVE7_SHIFT                                    26
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_NOC_TIMEOUT_RESERVE7_MASK                                     0x04000000
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_NOC_TIMEOUT_RESERVE8_SHIFT                                    27
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_NOC_TIMEOUT_RESERVE8_MASK                                     0x08000000
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_NOC_TIMEOUT_RESERVE9_SHIFT                                    28
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_NOC_TIMEOUT_RESERVE9_MASK                                     0x10000000
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_NOC_TIMEOUT_RESERVE10_SHIFT                                   29
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_NOC_TIMEOUT_RESERVE10_MASK                                    0x20000000
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_NOC_TIMEOUT_RESERVE11_SHIFT                                   30
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_NOC_TIMEOUT_RESERVE11_MASK                                    0x40000000
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_NOC_TIMEOUT_RESERVE12_SHIFT                                   31
#define PCTRL_SYSCFG_NOC_PORT_TIMEOUT_SYSCFG_NOC_TIMEOUT_RESERVE12_MASK                                    0x80000000
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS               0x144c
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_DPESM_HSS1_NO_PENDING_TRANS_R_SHIFT                           0
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_DPESM_HSS1_NO_PENDING_TRANS_R_MASK                            0x00000001
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_DPESM_HSS1_NO_PENDING_TRANS_W_SHIFT                           1
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_DPESM_HSS1_NO_PENDING_TRANS_W_MASK                            0x00000002
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_SYS0_HSS1_CFG_NO_PENDING_TRANS_R_SHIFT                        2
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_SYS0_HSS1_CFG_NO_PENDING_TRANS_R_MASK                         0x00000004
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_SYS0_HSS1_CFG_NO_PENDING_TRANS_W_SHIFT                        3
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_SYS0_HSS1_CFG_NO_PENDING_TRANS_W_MASK                         0x00000008
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_UFSCTRL_HSS1_NO_PENDING_TRANS_R_SHIFT                         4
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_UFSCTRL_HSS1_NO_PENDING_TRANS_R_MASK                          0x00000010
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_UFSCTRL_HSS1_NO_PENDING_TRANS_W_SHIFT                         5
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_UFSCTRL_HSS1_NO_PENDING_TRANS_W_MASK                          0x00000020
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_UFSESI_HSS1_NO_PENDING_TRANS_R_SHIFT                          6
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_UFSESI_HSS1_NO_PENDING_TRANS_R_MASK                           0x00000040
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_UFSESI_HSS1_NO_PENDING_TRANS_W_SHIFT                          7
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_UFSESI_HSS1_NO_PENDING_TRANS_W_MASK                           0x00000080
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_USB_HSS1_DATA_NO_PENDING_TRANS_R_SHIFT                        8
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_USB_HSS1_DATA_NO_PENDING_TRANS_R_MASK                         0x00000100
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_USB_HSS1_DATA_NO_PENDING_TRANS_W_SHIFT                        9
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_USB_HSS1_DATA_NO_PENDING_TRANS_W_MASK                         0x00000200
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_HSS1_DCDR_NO_PENDING_TRANS_SHIFT                              10
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_HSS1_DCDR_NO_PENDING_TRANS_MASK                               0x00000400
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_HSS1_NOC_SERVICE_NO_PENDING_TRANS_R_SHIFT                     11
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_HSS1_NOC_SERVICE_NO_PENDING_TRANS_R_MASK                      0x00000800
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_HSS1_NOC_SERVICE_NO_PENDING_TRANS_W_SHIFT                     12
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_HSS1_NOC_SERVICE_NO_PENDING_TRANS_W_MASK                      0x00001000
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_HSS1_SYS0_CFG_NO_PENDING_TRANS_SHIFT                          13
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_HSS1_SYS0_CFG_NO_PENDING_TRANS_MASK                           0x00002000
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_HSS1_SYS0_DATA_NO_PENDING_TRANS_SHIFT                         14
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_HSS1_SYS0_DATA_NO_PENDING_TRANS_MASK                          0x00004000
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_HSS1_SYS0_RT_NO_PENDING_TRANS_SHIFT                           15
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_HSS1_SYS0_RT_NO_PENDING_TRANS_MASK                            0x00008000
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_HSS1_USB_CFG_NO_PENDING_TRANS_SHIFT                           16
#define PCTRL_HSS1_NOC_PORT_NO_PENDING_TRANS_HSS1_USB_CFG_NO_PENDING_TRANS_MASK                            0x00010000
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS               0x1450
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_PCIE0_HSS2_NO_PENDING_TRANS_R_SHIFT                           0
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_PCIE0_HSS2_NO_PENDING_TRANS_R_MASK                            0x00000001
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_PCIE0_HSS2_NO_PENDING_TRANS_W_SHIFT                           1
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_PCIE0_HSS2_NO_PENDING_TRANS_W_MASK                            0x00000002
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_PCIE1_HSS2_NO_PENDING_TRANS_R_SHIFT                           2
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_PCIE1_HSS2_NO_PENDING_TRANS_R_MASK                            0x00000004
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_PCIE1_HSS2_NO_PENDING_TRANS_W_SHIFT                           3
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_PCIE1_HSS2_NO_PENDING_TRANS_W_MASK                            0x00000008
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_PCIE2_HSS2_NO_PENDING_TRANS_R_SHIFT                           4
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_PCIE2_HSS2_NO_PENDING_TRANS_R_MASK                            0x00000010
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_PCIE2_HSS2_NO_PENDING_TRANS_W_SHIFT                           5
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_PCIE2_HSS2_NO_PENDING_TRANS_W_MASK                            0x00000020
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_PCIE3_HSS2_NO_PENDING_TRANS_R_SHIFT                           6
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_PCIE3_HSS2_NO_PENDING_TRANS_R_MASK                            0x00000040
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_PCIE3_HSS2_NO_PENDING_TRANS_W_SHIFT                           7
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_PCIE3_HSS2_NO_PENDING_TRANS_W_MASK                            0x00000080
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_SDIO_HSS2_DATA_NO_PENDING_TRANS_R_SHIFT                       8
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_SDIO_HSS2_DATA_NO_PENDING_TRANS_R_MASK                        0x00000100
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_SDIO_HSS2_DATA_NO_PENDING_TRANS_W_SHIFT                       9
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_SDIO_HSS2_DATA_NO_PENDING_TRANS_W_MASK                        0x00000200
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_SYS1_HSS2_CFG_NO_PENDING_TRANS_R_SHIFT                        10
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_SYS1_HSS2_CFG_NO_PENDING_TRANS_R_MASK                         0x00000400
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_SYS1_HSS2_CFG_NO_PENDING_TRANS_W_SHIFT                        11
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_SYS1_HSS2_CFG_NO_PENDING_TRANS_W_MASK                         0x00000800
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_TCU_HSS2_NO_PENDING_TRANS_R_SHIFT                             12
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_TCU_HSS2_NO_PENDING_TRANS_R_MASK                              0x00001000
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_TCU_HSS2_NO_PENDING_TRANS_W_SHIFT                             13
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_TCU_HSS2_NO_PENDING_TRANS_W_MASK                              0x00002000
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_HSS2_DCDR_CFG_NO_PENDING_TRANS_SHIFT                          14
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_HSS2_DCDR_CFG_NO_PENDING_TRANS_MASK                           0x00004000
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_HSS2_NOC_SERVICE_NO_PENDING_TRANS_R_SHIFT                     15
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_HSS2_NOC_SERVICE_NO_PENDING_TRANS_R_MASK                      0x00008000
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_HSS2_NOC_SERVICE_NO_PENDING_TRANS_W_SHIFT                     16
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_HSS2_NOC_SERVICE_NO_PENDING_TRANS_W_MASK                      0x00010000
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_HSS2_PCIE0_CFG_NO_PENDING_TRANS_SHIFT                         17
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_HSS2_PCIE0_CFG_NO_PENDING_TRANS_MASK                          0x00020000
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_HSS2_PCIE1_CFG_NO_PENDING_TRANS_SHIFT                         18
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_HSS2_PCIE1_CFG_NO_PENDING_TRANS_MASK                          0x00040000
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_HSS2_PCIE2_CFG_NO_PENDING_TRANS_SHIFT                         19
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_HSS2_PCIE2_CFG_NO_PENDING_TRANS_MASK                          0x00080000
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_HSS2_PCIE3_CFG_NO_PENDING_TRANS_SHIFT                         20
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_HSS2_PCIE3_CFG_NO_PENDING_TRANS_MASK                          0x00100000
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_HSS2_SDIO_CFG_NO_PENDING_TRANS_SHIFT                          21
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_HSS2_SDIO_CFG_NO_PENDING_TRANS_MASK                           0x00200000
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_HSS2_SYS1_CFG_NO_PENDING_TRANS_SHIFT                          22
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_HSS2_SYS1_CFG_NO_PENDING_TRANS_MASK                           0x00400000
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_HSS2_SYS1_DATA_NO_PENDING_TRANS_SHIFT                         23
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_HSS2_SYS1_DATA_NO_PENDING_TRANS_MASK                          0x00800000
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_HSS2_SYS1_RT_NO_PENDING_TRANS_SHIFT                           24
#define PCTRL_HSS2_NOC_PORT_NO_PENDING_TRANS_HSS2_SYS1_RT_NO_PENDING_TRANS_MASK                            0x01000000
#define PCTRL_HSS2_SUB_NOC_PORT_NO_PENDING_TRANS           0x1454
#define PCTRL_HSS2_SUB_NOC_PORT_NO_PENDING_TRANS_PCIE4_HSS2_NO_PENDING_TRANS_R_SHIFT                       0
#define PCTRL_HSS2_SUB_NOC_PORT_NO_PENDING_TRANS_PCIE4_HSS2_NO_PENDING_TRANS_R_MASK                        0x00000001
#define PCTRL_HSS2_SUB_NOC_PORT_NO_PENDING_TRANS_PCIE4_HSS2_NO_PENDING_TRANS_W_SHIFT                       1
#define PCTRL_HSS2_SUB_NOC_PORT_NO_PENDING_TRANS_PCIE4_HSS2_NO_PENDING_TRANS_W_MASK                        0x00000002
#define PCTRL_HSS2_SUB_NOC_PORT_NO_PENDING_TRANS_XGMAC_HSS2_NO_PENDING_TRANS_R_SHIFT                       2
#define PCTRL_HSS2_SUB_NOC_PORT_NO_PENDING_TRANS_XGMAC_HSS2_NO_PENDING_TRANS_R_MASK                        0x00000004
#define PCTRL_HSS2_SUB_NOC_PORT_NO_PENDING_TRANS_XGMAC_HSS2_NO_PENDING_TRANS_W_SHIFT                       3
#define PCTRL_HSS2_SUB_NOC_PORT_NO_PENDING_TRANS_XGMAC_HSS2_NO_PENDING_TRANS_W_MASK                        0x00000008
#define PCTRL_HSS2_SUB_NOC_PORT_NO_PENDING_TRANS_HSS2_DCDRSUB_CFG_NO_PENDING_TRANS_SHIFT                   4
#define PCTRL_HSS2_SUB_NOC_PORT_NO_PENDING_TRANS_HSS2_DCDRSUB_CFG_NO_PENDING_TRANS_MASK                    0x00000010
#define PCTRL_HSS2_SUB_NOC_PORT_NO_PENDING_TRANS_HSS2SUB_NOC_SERVICE_NO_PENDING_TRANS_R_SHIFT              5
#define PCTRL_HSS2_SUB_NOC_PORT_NO_PENDING_TRANS_HSS2SUB_NOC_SERVICE_NO_PENDING_TRANS_R_MASK               0x00000020
#define PCTRL_HSS2_SUB_NOC_PORT_NO_PENDING_TRANS_HSS2SUB_NOC_SERVICE_NO_PENDING_TRANS_W_SHIFT              6
#define PCTRL_HSS2_SUB_NOC_PORT_NO_PENDING_TRANS_HSS2SUB_NOC_SERVICE_NO_PENDING_TRANS_W_MASK               0x00000040
#define PCTRL_HSS2_SUB_NOC_PORT_NO_PENDING_TRANS_HSS2_PCIE4_CFG_NO_PENDING_TRANS_SHIFT                     7
#define PCTRL_HSS2_SUB_NOC_PORT_NO_PENDING_TRANS_HSS2_PCIE4_CFG_NO_PENDING_TRANS_MASK                      0x00000080
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS               0x1458
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_DEBUG_XRSE_NO_PENDING_TRANS_R_SHIFT                           0
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_DEBUG_XRSE_NO_PENDING_TRANS_R_MASK                            0x00000001
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_DEBUG_XRSE_NO_PENDING_TRANS_W_SHIFT                           1
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_DEBUG_XRSE_NO_PENDING_TRANS_W_MASK                            0x00000002
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_DMA_XRSE_NO_PENDING_TRANS_R_SHIFT                             2
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_DMA_XRSE_NO_PENDING_TRANS_R_MASK                              0x00000004
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_DMA_XRSE_NO_PENDING_TRANS_W_SHIFT                             3
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_DMA_XRSE_NO_PENDING_TRANS_W_MASK                              0x00000008
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_E100LLPP_XRSE_NO_PENDING_TRANS_R_SHIFT                        4
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_E100LLPP_XRSE_NO_PENDING_TRANS_R_MASK                         0x00000010
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_E100LLPP_XRSE_NO_PENDING_TRANS_W_SHIFT                        5
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_E100LLPP_XRSE_NO_PENDING_TRANS_W_MASK                         0x00000020
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_E100MM_XRSE_NO_PENDING_TRANS_R_SHIFT                          6
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_E100MM_XRSE_NO_PENDING_TRANS_R_MASK                           0x00000040
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_E100MM_XRSE_NO_PENDING_TRANS_W_SHIFT                          7
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_E100MM_XRSE_NO_PENDING_TRANS_W_MASK                           0x00000080
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_KM_XRSE_NO_PENDING_TRANS_R_SHIFT                              8
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_KM_XRSE_NO_PENDING_TRANS_R_MASK                               0x00000100
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_KM_XRSE_NO_PENDING_TRANS_W_SHIFT                              9
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_KM_XRSE_NO_PENDING_TRANS_W_MASK                               0x00000200
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_SCE_XRSE_NO_PENDING_TRANS_R_SHIFT                             10
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_SCE_XRSE_NO_PENDING_TRANS_R_MASK                              0x00000400
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_SCE_XRSE_NO_PENDING_TRANS_W_SHIFT                             11
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_SCE_XRSE_NO_PENDING_TRANS_W_MASK                              0x00000800
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_SYS0CFG_XRSE_NO_PENDING_TRANS_R_SHIFT                         12
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_SYS0CFG_XRSE_NO_PENDING_TRANS_R_MASK                          0x00001000
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_SYS0CFG_XRSE_NO_PENDING_TRANS_W_SHIFT                         13
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_SYS0CFG_XRSE_NO_PENDING_TRANS_W_MASK                          0x00002000
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_XRSE_DCDR0_NO_PENDING_TRANS_SHIFT                             14
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_XRSE_DCDR0_NO_PENDING_TRANS_MASK                              0x00004000
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_XRSE_DCDR1_NO_PENDING_TRANS_SHIFT                             15
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_XRSE_DCDR1_NO_PENDING_TRANS_MASK                              0x00008000
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_XRSE_DCDR2_NO_PENDING_TRANS_SHIFT                             16
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_XRSE_DCDR2_NO_PENDING_TRANS_MASK                              0x00010000
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_XRSE_E100UB_NO_PENDING_TRANS_SHIFT                            17
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_XRSE_E100UB_NO_PENDING_TRANS_MASK                             0x00020000
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_XRSE_E100ACE_NO_PENDING_TRANS_SHIFT                           18
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_XRSE_E100ACE_NO_PENDING_TRANS_MASK                            0x00040000
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_XRSE_LPISAO_NO_PENDING_TRANS_SHIFT                            19
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_XRSE_LPISAO_NO_PENDING_TRANS_MASK                             0x00080000
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_XRSE_NOC_SERVICE_NO_PENDING_TRANS_R_SHIFT                     20
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_XRSE_NOC_SERVICE_NO_PENDING_TRANS_R_MASK                      0x00100000
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_XRSE_NOC_SERVICE_NO_PENDING_TRANS_W_SHIFT                     21
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_XRSE_NOC_SERVICE_NO_PENDING_TRANS_W_MASK                      0x00200000
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_XRSE_SYS0CFG_NO_PENDING_TRANS_SHIFT                           22
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_XRSE_SYS0CFG_NO_PENDING_TRANS_MASK                            0x00400000
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_XRSE_SYS0DATA_NO_PENDING_TRANS_SHIFT                          23
#define PCTRL_XRSE_NOC_PORT_NO_PENDING_TRANS_XRSE_SYS0DATA_NO_PENDING_TRANS_MASK                           0x00800000
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS                0x145c
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_DEOC_CPU_NO_PENDING_TRANS_R_SHIFT                              0
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_DEOC_CPU_NO_PENDING_TRANS_R_MASK                               0x00000001
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_DEOC_CPU_NO_PENDING_TRANS_W_SHIFT                              1
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_DEOC_CPU_NO_PENDING_TRANS_W_MASK                               0x00000002
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_GICDATA_CPU_NO_PENDING_TRANS_R_SHIFT                           2
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_GICDATA_CPU_NO_PENDING_TRANS_R_MASK                            0x00000004
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_GICDATA_CPU_NO_PENDING_TRANS_W_SHIFT                           3
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_GICDATA_CPU_NO_PENDING_TRANS_W_MASK                            0x00000008
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_M3BUSCFG_CPU_NO_PENDING_TRANS_R_SHIFT                          4
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_M3BUSCFG_CPU_NO_PENDING_TRANS_R_MASK                           0x00000010
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_M3BUSCFG_CPU_NO_PENDING_TRANS_W_SHIFT                          5
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_M3BUSCFG_CPU_NO_PENDING_TRANS_W_MASK                           0x00000020
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_M3BUSDATA_CPU_NO_PENDING_TRANS_R_SHIFT                         6
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_M3BUSDATA_CPU_NO_PENDING_TRANS_R_MASK                          0x00000040
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_M3BUSDATA_CPU_NO_PENDING_TRANS_W_SHIFT                         7
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_M3BUSDATA_CPU_NO_PENDING_TRANS_W_MASK                          0x00000080
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_PP_CPU_NO_PENDING_TRANS_R_SHIFT                                8
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_PP_CPU_NO_PENDING_TRANS_R_MASK                                 0x00000100
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_PP_CPU_NO_PENDING_TRANS_W_SHIFT                                9
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_PP_CPU_NO_PENDING_TRANS_W_MASK                                 0x00000200
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_SYSCFG_CPU_NO_PENDING_TRANS_R_SHIFT                            10
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_SYSCFG_CPU_NO_PENDING_TRANS_R_MASK                             0x00000400
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_SYSCFG_CPU_NO_PENDING_TRANS_W_SHIFT                            11
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_SYSCFG_CPU_NO_PENDING_TRANS_W_MASK                             0x00000800
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_CPU_CRG_NO_PENDING_TRANS_SHIFT                                 12
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_CPU_CRG_NO_PENDING_TRANS_MASK                                  0x00001000
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_CPU_GICCFG_NO_PENDING_TRANS_SHIFT                              13
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_CPU_GICCFG_NO_PENDING_TRANS_MASK                               0x00002000
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_CPU_M3BUSCFG_NO_PENDING_TRANS_SHIFT                            14
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_CPU_M3BUSCFG_NO_PENDING_TRANS_MASK                             0x00004000
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_CPU_NOC_SERVICE_NO_PENDING_TRANS_R_SHIFT                       15
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_CPU_NOC_SERVICE_NO_PENDING_TRANS_R_MASK                        0x00008000
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_CPU_NOC_SERVICE_NO_PENDING_TRANS_W_SHIFT                       16
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_CPU_NOC_SERVICE_NO_PENDING_TRANS_W_MASK                        0x00010000
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_CPU_SYSCFG_NO_PENDING_TRANS_SHIFT                              17
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_CPU_SYSCFG_NO_PENDING_TRANS_MASK                               0x00020000
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_CPU_SYSDATA_NO_PENDING_TRANS_SHIFT                             18
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_CPU_SYSDATA_NO_PENDING_TRANS_MASK                              0x00040000
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_CPU_UTILITY_NO_PENDING_TRANS_SHIFT                             19
#define PCTRL_CPU_NOC_PORT_NO_PENDING_TRANS_CPU_UTILITY_NO_PENDING_TRANS_MASK                              0x00080000
#define PCTRL_GPUCFG_NOC_PORT_NO_PENDING_TRANS             0x1460
#define PCTRL_GPUCFG_NOC_PORT_NO_PENDING_TRANS_DEOC_GPU_NO_PENDING_TRANS_R_SHIFT                           0
#define PCTRL_GPUCFG_NOC_PORT_NO_PENDING_TRANS_DEOC_GPU_NO_PENDING_TRANS_R_MASK                            0x00000001
#define PCTRL_GPUCFG_NOC_PORT_NO_PENDING_TRANS_DEOC_GPU_NO_PENDING_TRANS_W_SHIFT                           1
#define PCTRL_GPUCFG_NOC_PORT_NO_PENDING_TRANS_DEOC_GPU_NO_PENDING_TRANS_W_MASK                            0x00000002
#define PCTRL_GPUCFG_NOC_PORT_NO_PENDING_TRANS_SYSCFG_GPU_NO_PENDING_TRANS_R_SHIFT                         2
#define PCTRL_GPUCFG_NOC_PORT_NO_PENDING_TRANS_SYSCFG_GPU_NO_PENDING_TRANS_R_MASK                          0x00000004
#define PCTRL_GPUCFG_NOC_PORT_NO_PENDING_TRANS_SYSCFG_GPU_NO_PENDING_TRANS_W_SHIFT                         3
#define PCTRL_GPUCFG_NOC_PORT_NO_PENDING_TRANS_SYSCFG_GPU_NO_PENDING_TRANS_W_MASK                          0x00000008
#define PCTRL_GPUCFG_NOC_PORT_NO_PENDING_TRANS_GPU_MAGNI_NO_PENDING_TRANS_SHIFT                            4
#define PCTRL_GPUCFG_NOC_PORT_NO_PENDING_TRANS_GPU_MAGNI_NO_PENDING_TRANS_MASK                             0x00000010
#define PCTRL_GPUCFG_NOC_PORT_NO_PENDING_TRANS_GPUCFG_NOC_SERVICE_NO_PENDING_TRANS_R_SHIFT                 5
#define PCTRL_GPUCFG_NOC_PORT_NO_PENDING_TRANS_GPUCFG_NOC_SERVICE_NO_PENDING_TRANS_R_MASK                  0x00000020
#define PCTRL_GPUCFG_NOC_PORT_NO_PENDING_TRANS_GPUCFG_NOC_SERVICE_NO_PENDING_TRANS_W_SHIFT                 6
#define PCTRL_GPUCFG_NOC_PORT_NO_PENDING_TRANS_GPUCFG_NOC_SERVICE_NO_PENDING_TRANS_W_MASK                  0x00000040
#define PCTRL_GPUCFG_NOC_PORT_NO_PENDING_TRANS_GPU_SUBCHIP_NO_PENDING_TRANS_SHIFT                          7
#define PCTRL_GPUCFG_NOC_PORT_NO_PENDING_TRANS_GPU_SUBCHIP_NO_PENDING_TRANS_MASK                           0x00000080
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS          0x1464
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_DDRCFG_P0_TGT_NO_PENDING_TRANS_SHIFT           0
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_DDRCFG_P0_TGT_NO_PENDING_TRANS_MASK            0x00000001
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_DDRCFG_P1_TGT_NO_PENDING_TRANS_SHIFT           1
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_DDRCFG_P1_TGT_NO_PENDING_TRANS_MASK            0x00000002
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_DDRCFG_P2_TGT_NO_PENDING_TRANS_SHIFT           2
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_DDRCFG_P2_TGT_NO_PENDING_TRANS_MASK            0x00000004
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_DDRCFG_P3_TGT_NO_PENDING_TRANS_SHIFT           3
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_DDRCFG_P3_TGT_NO_PENDING_TRANS_MASK            0x00000008
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_SYSCUB_P0_TGT_NO_PENDING_TRANS_SHIFT           4
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_SYSCUB_P0_TGT_NO_PENDING_TRANS_MASK            0x00000010
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_SYSCUB_P1_TGT_NO_PENDING_TRANS_SHIFT           5
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_SYSCUB_P1_TGT_NO_PENDING_TRANS_MASK            0x00000020
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_SYSCUB_P2_TGT_NO_PENDING_TRANS_SHIFT           6
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_SYSCUB_P2_TGT_NO_PENDING_TRANS_MASK            0x00000040
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_SYSCUB_P3_TGT_NO_PENDING_TRANS_SHIFT           7
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_SYSCUB_P3_TGT_NO_PENDING_TRANS_MASK            0x00000080
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_SYSMEM_P0_TGT_NO_PENDING_TRANS_SHIFT           8
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_SYSMEM_P0_TGT_NO_PENDING_TRANS_MASK            0x00000100
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_SYSMEM_P1_TGT_NO_PENDING_TRANS_SHIFT           9
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_SYSMEM_P1_TGT_NO_PENDING_TRANS_MASK            0x00000200
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_SYSMEM_P2_TGT_NO_PENDING_TRANS_SHIFT           10
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_SYSMEM_P2_TGT_NO_PENDING_TRANS_MASK            0x00000400
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_SYSMEM_P3_TGT_NO_PENDING_TRANS_SHIFT           11
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_SYSMEM_P3_TGT_NO_PENDING_TRANS_MASK            0x00000800
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_USA_SEC_P0_TGT_NO_PENDING_TRANS_SHIFT          12
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_USA_SEC_P0_TGT_NO_PENDING_TRANS_MASK           0x00001000
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_USA_SEC_P1_TGT_NO_PENDING_TRANS_SHIFT          13
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_USA_SEC_P1_TGT_NO_PENDING_TRANS_MASK           0x00002000
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_USA_SEC_P2_TGT_NO_PENDING_TRANS_SHIFT          14
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_USA_SEC_P2_TGT_NO_PENDING_TRANS_MASK           0x00004000
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_USA_SEC_P3_TGT_NO_PENDING_TRANS_SHIFT          15
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_USA_SEC_P3_TGT_NO_PENDING_TRANS_MASK           0x00008000
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_DJTAG_BROADCAST_APB4_32_RD_NO_PENDING_TRANS_SHIFT        16
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_DJTAG_BROADCAST_APB4_32_RD_NO_PENDING_TRANS_MASK         0x00010000
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_DJTAG_BROADCAST_APB4_32_WR_NO_PENDING_TRANS_SHIFT        17
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_DJTAG_BROADCAST_APB4_32_WR_NO_PENDING_TRANS_MASK         0x00020000
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_LPIS_BROADCAST_NSP_32_RD_NO_PENDING_TRANS_SHIFT          18
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_LPIS_BROADCAST_NSP_32_RD_NO_PENDING_TRANS_MASK           0x00040000
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_LPIS_BROADCAST_NSP_32_WR_NO_PENDING_TRANS_SHIFT          19
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_LPIS_BROADCAST_NSP_32_WR_NO_PENDING_TRANS_MASK           0x00080000
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_SYSCFG_BROADCAST_MRPMPU_APB4_32_RD_NO_PENDING_TRANS_SHIFT 20
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_SYSCFG_BROADCAST_MRPMPU_APB4_32_RD_NO_PENDING_TRANS_MASK  0x00100000
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_SYSCFG_BROADCAST_MRPMPU_APB4_32_WR_NO_PENDING_TRANS_SHIFT 21
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_SYSCFG_BROADCAST_MRPMPU_APB4_32_WR_NO_PENDING_TRANS_MASK  0x00200000
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_SYSCFG_BROADCAST_UHAUSA_APB4_32_RD_NO_PENDING_TRANS_SHIFT 22
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_SYSCFG_BROADCAST_UHAUSA_APB4_32_RD_NO_PENDING_TRANS_MASK  0x00400000
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_SYSCFG_BROADCAST_UHAUSA_APB4_32_WR_NO_PENDING_TRANS_SHIFT 23
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_SYSCFG_BROADCAST_UHAUSA_APB4_32_WR_NO_PENDING_TRANS_MASK  0x00800000
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_XCTRLDDR_BROADCAST_AHBLITE_32_RD_NO_PENDING_TRANS_SHIFT  24
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_XCTRLDDR_BROADCAST_AHBLITE_32_RD_NO_PENDING_TRANS_MASK   0x01000000
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_XCTRLDDR_BROADCAST_AHBLITE_32_WR_NO_PENDING_TRANS_SHIFT  25
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_XCTRLDDR_BROADCAST_AHBLITE_32_WR_NO_PENDING_TRANS_MASK   0x02000000
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_NOC_SERVICE_RD_NO_PENDING_TRANS_SHIFT          26
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_NOC_SERVICE_RD_NO_PENDING_TRANS_MASK           0x04000000
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_NOC_SERVICE_WR_NO_PENDING_TRANS_SHIFT          27
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_NOC_SERVICE_WR_NO_PENDING_TRANS_MASK           0x08000000
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_INTERNAL_BROADCAST_DDRCFG_TGT_NO_PENDING_TRANS_SHIFT     28
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_INTERNAL_BROADCAST_DDRCFG_TGT_NO_PENDING_TRANS_MASK      0x10000000
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_INTERNAL_BROADCAST_SYSCUB_TGT_NO_PENDING_TRANS_SHIFT     29
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_INTERNAL_BROADCAST_SYSCUB_TGT_NO_PENDING_TRANS_MASK      0x20000000
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_INTERNAL_BROADCAST_SYSMEM_TGT_NO_PENDING_TRANS_SHIFT     30
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_INTERNAL_BROADCAST_SYSMEM_TGT_NO_PENDING_TRANS_MASK      0x40000000
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_NO_PENDING_TRANS_RESERVE0_SHIFT                31
#define PCTRL_BROADCAST_NOC_PORT_NO_PENDING_TRANS_BROADCAST_NO_PENDING_TRANS_RESERVE0_MASK                 0x80000000
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS                0x1468
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DCC_DMA_AXI4_64_RD_NO_PENDING_TRANS_SHIFT                      0
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DCC_DMA_AXI4_64_RD_NO_PENDING_TRANS_MASK                       0x00000001
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DCC_DMA_AXI4_64_WR_NO_PENDING_TRANS_SHIFT                      1
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DCC_DMA_AXI4_64_WR_NO_PENDING_TRANS_MASK                       0x00000002
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA0_DMA_AXI4_64_RD_NO_PENDING_TRANS_SHIFT                     2
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA0_DMA_AXI4_64_RD_NO_PENDING_TRANS_MASK                      0x00000004
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA0_DMA_AXI4_64_WR_NO_PENDING_TRANS_SHIFT                     3
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA0_DMA_AXI4_64_WR_NO_PENDING_TRANS_MASK                      0x00000008
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA1_DMA_AXI4_64_RD_NO_PENDING_TRANS_SHIFT                     4
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA1_DMA_AXI4_64_RD_NO_PENDING_TRANS_MASK                      0x00000010
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA1_DMA_AXI4_64_WR_NO_PENDING_TRANS_SHIFT                     5
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA1_DMA_AXI4_64_WR_NO_PENDING_TRANS_MASK                      0x00000020
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_PERF_DMA_AXI4_128_RD_NO_PENDING_TRANS_SHIFT                    6
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_PERF_DMA_AXI4_128_RD_NO_PENDING_TRANS_MASK                     0x00000040
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_PERF_DMA_AXI4_128_WR_NO_PENDING_TRANS_SHIFT                    7
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_PERF_DMA_AXI4_128_WR_NO_PENDING_TRANS_MASK                     0x00000080
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_SCECOMM_DMA_AXI4_64_RD_NO_PENDING_TRANS_SHIFT                  8
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_SCECOMM_DMA_AXI4_64_RD_NO_PENDING_TRANS_MASK                   0x00000100
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_SCECOMM_DMA_AXI4_64_WR_NO_PENDING_TRANS_SHIFT                  9
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_SCECOMM_DMA_AXI4_64_WR_NO_PENDING_TRANS_MASK                   0x00000200
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_SCESEC_DMA_AXI4_64_RD_NO_PENDING_TRANS_SHIFT                   10
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_SCESEC_DMA_AXI4_64_RD_NO_PENDING_TRANS_MASK                    0x00000400
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_SCESEC_DMA_AXI4_64_WR_NO_PENDING_TRANS_SHIFT                   11
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_SCESEC_DMA_AXI4_64_WR_NO_PENDING_TRANS_MASK                    0x00000800
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_SPI1DMA_DMA_AXI4_32_RD_NO_PENDING_TRANS_SHIFT                  12
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_SPI1DMA_DMA_AXI4_32_RD_NO_PENDING_TRANS_MASK                   0x00001000
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_SPI1DMA_DMA_AXI4_32_WR_NO_PENDING_TRANS_SHIFT                  13
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_SPI1DMA_DMA_AXI4_32_WR_NO_PENDING_TRANS_MASK                   0x00002000
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_SYSCFG_DMA_NSP_32_RD_NO_PENDING_TRANS_SHIFT                    14
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_SYSCFG_DMA_NSP_32_RD_NO_PENDING_TRANS_MASK                     0x00004000
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_SYSCFG_DMA_NSP_32_WR_NO_PENDING_TRANS_SHIFT                    15
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_SYSCFG_DMA_NSP_32_WR_NO_PENDING_TRANS_MASK                     0x00008000
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_XRCP_DMA_AXI4_128_RD_NO_PENDING_TRANS_SHIFT                    16
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_XRCP_DMA_AXI4_128_RD_NO_PENDING_TRANS_MASK                     0x00010000
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_XRCP_DMA_AXI4_128_WR_NO_PENDING_TRANS_SHIFT                    17
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_XRCP_DMA_AXI4_128_WR_NO_PENDING_TRANS_MASK                     0x00020000
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA_PERIDMA_APB4_32_TGT_NO_PENDING_TRANS_SHIFT                 18
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA_PERIDMA_APB4_32_TGT_NO_PENDING_TRANS_MASK                  0x00040000
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA_SYSCFG_AXI4_64_TGT_NO_PENDING_TRANS_SHIFT                  19
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA_SYSCFG_AXI4_64_TGT_NO_PENDING_TRANS_MASK                   0x00080000
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA_SYSDATA_AXI4_128_TGT_NO_PENDING_TRANS_SHIFT                20
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA_SYSDATA_AXI4_128_TGT_NO_PENDING_TRANS_MASK                 0x00100000
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA_XRCC_APB4_32_TGT_NO_PENDING_TRANS_SHIFT                    21
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA_XRCC_APB4_32_TGT_NO_PENDING_TRANS_MASK                     0x00200000
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA_NOC_SERVICE_RD_NO_PENDING_TRANS_SHIFT                      22
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA_NOC_SERVICE_RD_NO_PENDING_TRANS_MASK                       0x00400000
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA_NOC_SERVICE_WR_NO_PENDING_TRANS_SHIFT                      23
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA_NOC_SERVICE_WR_NO_PENDING_TRANS_MASK                       0x00800000
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA_NOC_NO_PENDING_TRANS_RESERVE0_SHIFT                        24
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA_NOC_NO_PENDING_TRANS_RESERVE0_MASK                         0x01000000
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA_NOC_NO_PENDING_TRANS_RESERVE1_SHIFT                        25
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA_NOC_NO_PENDING_TRANS_RESERVE1_MASK                         0x02000000
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA_NOC_NO_PENDING_TRANS_RESERVE2_SHIFT                        26
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA_NOC_NO_PENDING_TRANS_RESERVE2_MASK                         0x04000000
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA_NOC_NO_PENDING_TRANS_RESERVE3_SHIFT                        27
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA_NOC_NO_PENDING_TRANS_RESERVE3_MASK                         0x08000000
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA_NOC_NO_PENDING_TRANS_RESERVE4_SHIFT                        28
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA_NOC_NO_PENDING_TRANS_RESERVE4_MASK                         0x10000000
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA_NOC_NO_PENDING_TRANS_RESERVE5_SHIFT                        29
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA_NOC_NO_PENDING_TRANS_RESERVE5_MASK                         0x20000000
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA_NOC_NO_PENDING_TRANS_RESERVE6_SHIFT                        30
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA_NOC_NO_PENDING_TRANS_RESERVE6_MASK                         0x40000000
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA_NOC_NO_PENDING_TRANS_RESERVE7_SHIFT                        31
#define PCTRL_DMA_NOC_PORT_NO_PENDING_TRANS_DMA_NOC_NO_PENDING_TRANS_RESERVE7_MASK                         0x80000000
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS               0x146c
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_HSS1_SYS0_CFG_NSP_64_RD_NO_PENDING_TRANS_SHIFT                0
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_HSS1_SYS0_CFG_NSP_64_RD_NO_PENDING_TRANS_MASK                 0x00000001
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_HSS1_SYS0_CFG_NSP_64_WR_NO_PENDING_TRANS_SHIFT                1
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_HSS1_SYS0_CFG_NSP_64_WR_NO_PENDING_TRANS_MASK                 0x00000002
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_HSS1_SYS0_DATA_NSP_128_RD_NO_PENDING_TRANS_SHIFT              2
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_HSS1_SYS0_DATA_NSP_128_RD_NO_PENDING_TRANS_MASK               0x00000004
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_HSS1_SYS0_DATA_NSP_128_WR_NO_PENDING_TRANS_SHIFT              3
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_HSS1_SYS0_DATA_NSP_128_WR_NO_PENDING_TRANS_MASK               0x00000008
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_HSS1_SYS0_RT_NSP_64_RD_NO_PENDING_TRANS_SHIFT                 4
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_HSS1_SYS0_RT_NSP_64_RD_NO_PENDING_TRANS_MASK                  0x00000010
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_HSS1_SYS0_RT_NSP_64_WR_NO_PENDING_TRANS_SHIFT                 5
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_HSS1_SYS0_RT_NSP_64_WR_NO_PENDING_TRANS_MASK                  0x00000020
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_LPIS_SYS0_CFG_NSP_64_RD_NO_PENDING_TRANS_SHIFT                6
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_LPIS_SYS0_CFG_NSP_64_RD_NO_PENDING_TRANS_MASK                 0x00000040
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_LPIS_SYS0_CFG_NSP_64_WR_NO_PENDING_TRANS_SHIFT                7
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_LPIS_SYS0_CFG_NSP_64_WR_NO_PENDING_TRANS_MASK                 0x00000080
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_LPIS_SYS0_DATA_NSP_64_RD_NO_PENDING_TRANS_SHIFT               8
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_LPIS_SYS0_DATA_NSP_64_RD_NO_PENDING_TRANS_MASK                0x00000100
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_LPIS_SYS0_DATA_NSP_64_WR_NO_PENDING_TRANS_SHIFT               9
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_LPIS_SYS0_DATA_NSP_64_WR_NO_PENDING_TRANS_MASK                0x00000200
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_LPIS_SYS0_RT_NSP_64_RD_NO_PENDING_TRANS_SHIFT                 10
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_LPIS_SYS0_RT_NSP_64_RD_NO_PENDING_TRANS_MASK                  0x00000400
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_LPIS_SYS0_RT_NSP_64_WR_NO_PENDING_TRANS_SHIFT                 11
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_LPIS_SYS0_RT_NSP_64_WR_NO_PENDING_TRANS_MASK                  0x00000800
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYSCFG_SYS0_NSP_64_RD_NO_PENDING_TRANS_SHIFT                  12
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYSCFG_SYS0_NSP_64_RD_NO_PENDING_TRANS_MASK                   0x00001000
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYSCFG_SYS0_NSP_64_WR_NO_PENDING_TRANS_SHIFT                  13
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYSCFG_SYS0_NSP_64_WR_NO_PENDING_TRANS_MASK                   0x00002000
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_XRSE_SYS0_CFG_NSP_32_RD_NO_PENDING_TRANS_SHIFT                14
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_XRSE_SYS0_CFG_NSP_32_RD_NO_PENDING_TRANS_MASK                 0x00004000
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_XRSE_SYS0_CFG_NSP_32_WR_NO_PENDING_TRANS_SHIFT                15
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_XRSE_SYS0_CFG_NSP_32_WR_NO_PENDING_TRANS_MASK                 0x00008000
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_XRSE_SYS0_DATA_NSP_64_RD_NO_PENDING_TRANS_SHIFT               16
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_XRSE_SYS0_DATA_NSP_64_RD_NO_PENDING_TRANS_MASK                0x00010000
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_XRSE_SYS0_DATA_NSP_64_WR_NO_PENDING_TRANS_SHIFT               17
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_XRSE_SYS0_DATA_NSP_64_WR_NO_PENDING_TRANS_MASK                0x00020000
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYS0_SYSCFG_NSP_64_TGT_NO_PENDING_TRANS_SHIFT                 18
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYS0_SYSCFG_NSP_64_TGT_NO_PENDING_TRANS_MASK                  0x00040000
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYS0_SYSDATA_NSP_128_TGT_NO_PENDING_TRANS_SHIFT               19
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYS0_SYSDATA_NSP_128_TGT_NO_PENDING_TRANS_MASK                0x00080000
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYS0_SYSDATA_NSP_64_TGT_NO_PENDING_TRANS_SHIFT                20
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYS0_SYSDATA_NSP_64_TGT_NO_PENDING_TRANS_MASK                 0x00100000
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYS0_SYSDATA_RT_NSP_64_TGT_NO_PENDING_TRANS_SHIFT             21
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYS0_SYSDATA_RT_NSP_64_TGT_NO_PENDING_TRANS_MASK              0x00200000
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYS0_XRSE_CFG_NSP_64_TGT_NO_PENDING_TRANS_SHIFT               22
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYS0_XRSE_CFG_NSP_64_TGT_NO_PENDING_TRANS_MASK                0x00400000
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYS0_DSI_CFG_APB4_32_TGT_NO_PENDING_TRANS_SHIFT               23
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYS0_DSI_CFG_APB4_32_TGT_NO_PENDING_TRANS_MASK                0x00800000
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYS0_HSS1_CFG_NSP_32_TGT_NO_PENDING_TRANS_SHIFT               24
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYS0_HSS1_CFG_NSP_32_TGT_NO_PENDING_TRANS_MASK                0x01000000
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYS0_LPIS_CFG_NSP_64_TGT_NO_PENDING_TRANS_SHIFT               25
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYS0_LPIS_CFG_NSP_64_TGT_NO_PENDING_TRANS_MASK                0x02000000
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYS0_NOC_SERVICE_RD_NO_PENDING_TRANS_SHIFT                    26
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYS0_NOC_SERVICE_RD_NO_PENDING_TRANS_MASK                     0x04000000
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYS0_NOC_SERVICE_WR_NO_PENDING_TRANS_SHIFT                    27
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYS0_NOC_SERVICE_WR_NO_PENDING_TRANS_MASK                     0x08000000
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYS0_NOC_NO_PENDING_TRANS_RESERVE0_SHIFT                      28
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYS0_NOC_NO_PENDING_TRANS_RESERVE0_MASK                       0x10000000
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYS0_NOC_NO_PENDING_TRANS_RESERVE1_SHIFT                      29
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYS0_NOC_NO_PENDING_TRANS_RESERVE1_MASK                       0x20000000
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYS0_NOC_NO_PENDING_TRANS_RESERVE2_SHIFT                      30
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYS0_NOC_NO_PENDING_TRANS_RESERVE2_MASK                       0x40000000
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYS0_NOC_NO_PENDING_TRANS_RESERVE3_SHIFT                      31
#define PCTRL_SYS0_NOC_PORT_NO_PENDING_TRANS_SYS0_NOC_NO_PENDING_TRANS_RESERVE3_MASK                       0x80000000
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS               0x1470
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_HSS2_SYS1_CFG_NSP_32_RD_NO_PENDING_TRANS_SHIFT                0
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_HSS2_SYS1_CFG_NSP_32_RD_NO_PENDING_TRANS_MASK                 0x00000001
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_HSS2_SYS1_CFG_NSP_32_WR_NO_PENDING_TRANS_SHIFT                1
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_HSS2_SYS1_CFG_NSP_32_WR_NO_PENDING_TRANS_MASK                 0x00000002
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_HSS2_SYS1_DATA_NSP_128_RD_NO_PENDING_TRANS_SHIFT              2
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_HSS2_SYS1_DATA_NSP_128_RD_NO_PENDING_TRANS_MASK               0x00000004
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_HSS2_SYS1_DATA_NSP_128_WR_NO_PENDING_TRANS_SHIFT              3
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_HSS2_SYS1_DATA_NSP_128_WR_NO_PENDING_TRANS_MASK               0x00000008
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_HSS2_SYS1_RT_NSP_64_RD_NO_PENDING_TRANS_SHIFT                 4
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_HSS2_SYS1_RT_NSP_64_RD_NO_PENDING_TRANS_MASK                  0x00000010
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_HSS2_SYS1_RT_NSP_64_WR_NO_PENDING_TRANS_SHIFT                 5
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_HSS2_SYS1_RT_NSP_64_WR_NO_PENDING_TRANS_MASK                  0x00000020
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SATELLITE_SYS1_AXI4_64_RD_NO_PENDING_TRANS_SHIFT              6
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SATELLITE_SYS1_AXI4_64_RD_NO_PENDING_TRANS_MASK               0x00000040
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SATELLITE_SYS1_AXI4_64_WR_NO_PENDING_TRANS_SHIFT              7
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SATELLITE_SYS1_AXI4_64_WR_NO_PENDING_TRANS_MASK               0x00000080
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYSCFG_SYS1_NSP_32_RD_NO_PENDING_TRANS_SHIFT                  8
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYSCFG_SYS1_NSP_32_RD_NO_PENDING_TRANS_MASK                   0x00000100
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYSCFG_SYS1_NSP_32_WR_NO_PENDING_TRANS_SHIFT                  9
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYSCFG_SYS1_NSP_32_WR_NO_PENDING_TRANS_MASK                   0x00000200
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_HSS2_CFG_NSP_64_TGT_NO_PENDING_TRANS_SHIFT               10
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_HSS2_CFG_NSP_64_TGT_NO_PENDING_TRANS_MASK                0x00000400
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_SATELLITE_APB4_32_TGT_NO_PENDING_TRANS_SHIFT             11
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_SATELLITE_APB4_32_TGT_NO_PENDING_TRANS_MASK              0x00000800
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_SYSCFG_NSP_64_TGT_NO_PENDING_TRANS_SHIFT                 12
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_SYSCFG_NSP_64_TGT_NO_PENDING_TRANS_MASK                  0x00001000
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_SYSDATA_NSP_128_TGT_NO_PENDING_TRANS_SHIFT               13
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_SYSDATA_NSP_128_TGT_NO_PENDING_TRANS_MASK                0x00002000
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_SYSDATA_RT_NSP_64_TGT_NO_PENDING_TRANS_SHIFT             14
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_SYSDATA_RT_NSP_64_TGT_NO_PENDING_TRANS_MASK              0x00004000
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_SERVICE_RD_NO_PENDING_TRANS_SHIFT                    15
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_SERVICE_RD_NO_PENDING_TRANS_MASK                     0x00008000
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_SERVICE_WR_NO_PENDING_TRANS_SHIFT                    16
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_SERVICE_WR_NO_PENDING_TRANS_MASK                     0x00010000
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_NO_PENDING_TRANS_RESERVE0_SHIFT                      17
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_NO_PENDING_TRANS_RESERVE0_MASK                       0x00020000
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_NO_PENDING_TRANS_RESERVE1_SHIFT                      18
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_NO_PENDING_TRANS_RESERVE1_MASK                       0x00040000
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_NO_PENDING_TRANS_RESERVE2_SHIFT                      19
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_NO_PENDING_TRANS_RESERVE2_MASK                       0x00080000
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_NO_PENDING_TRANS_RESERVE3_SHIFT                      20
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_NO_PENDING_TRANS_RESERVE3_MASK                       0x00100000
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_NO_PENDING_TRANS_RESERVE4_SHIFT                      21
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_NO_PENDING_TRANS_RESERVE4_MASK                       0x00200000
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_NO_PENDING_TRANS_RESERVE5_SHIFT                      22
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_NO_PENDING_TRANS_RESERVE5_MASK                       0x00400000
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_NO_PENDING_TRANS_RESERVE6_SHIFT                      23
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_NO_PENDING_TRANS_RESERVE6_MASK                       0x00800000
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_NO_PENDING_TRANS_RESERVE7_SHIFT                      24
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_NO_PENDING_TRANS_RESERVE7_MASK                       0x01000000
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_NO_PENDING_TRANS_RESERVE8_SHIFT                      25
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_NO_PENDING_TRANS_RESERVE8_MASK                       0x02000000
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_NO_PENDING_TRANS_RESERVE9_SHIFT                      26
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_NO_PENDING_TRANS_RESERVE9_MASK                       0x04000000
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_NO_PENDING_TRANS_RESERVE10_SHIFT                     27
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_NO_PENDING_TRANS_RESERVE10_MASK                      0x08000000
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_NO_PENDING_TRANS_RESERVE11_SHIFT                     28
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_NO_PENDING_TRANS_RESERVE11_MASK                      0x10000000
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_NO_PENDING_TRANS_RESERVE12_SHIFT                     29
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_NO_PENDING_TRANS_RESERVE12_MASK                      0x20000000
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_NO_PENDING_TRANS_RESERVE13_SHIFT                     30
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_NO_PENDING_TRANS_RESERVE13_MASK                      0x40000000
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_NO_PENDING_TRANS_RESERVE14_SHIFT                     31
#define PCTRL_SYS1_NOC_PORT_NO_PENDING_TRANS_SYS1_NOC_NO_PENDING_TRANS_RESERVE14_MASK                      0x80000000
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS             0x1474
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_CPU_SYSDATA_AXI4_64_RD_NO_PENDING_TRANS_SHIFT               0
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_CPU_SYSDATA_AXI4_64_RD_NO_PENDING_TRANS_MASK                0x00000001
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_CPU_SYSDATA_AXI4_64_WR_NO_PENDING_TRANS_SHIFT               1
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_CPU_SYSDATA_AXI4_64_WR_NO_PENDING_TRANS_MASK                0x00000002
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_CSI_SYSDATA_AXI4_128_RD_NO_PENDING_TRANS_SHIFT              2
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_CSI_SYSDATA_AXI4_128_RD_NO_PENDING_TRANS_MASK               0x00000004
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_CSI_SYSDATA_AXI4_128_WR_NO_PENDING_TRANS_SHIFT              3
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_CSI_SYSDATA_AXI4_128_WR_NO_PENDING_TRANS_MASK               0x00000008
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_DMATBU_SYSDATA_AXI4_128_RD_NO_PENDING_TRANS_SHIFT           4
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_DMATBU_SYSDATA_AXI4_128_RD_NO_PENDING_TRANS_MASK            0x00000010
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_DMATBU_SYSDATA_AXI4_128_WR_NO_PENDING_TRANS_SHIFT           5
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_DMATBU_SYSDATA_AXI4_128_WR_NO_PENDING_TRANS_MASK            0x00000020
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_PERIDBG_SYSDATA_APB4_32_RD_NO_PENDING_TRANS_SHIFT           6
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_PERIDBG_SYSDATA_APB4_32_RD_NO_PENDING_TRANS_MASK            0x00000040
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_PERIDBG_SYSDATA_APB4_32_WR_NO_PENDING_TRANS_SHIFT           7
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_PERIDBG_SYSDATA_APB4_32_WR_NO_PENDING_TRANS_MASK            0x00000080
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_PERIDBG_SYSDATA_AXI4_64_RD_NO_PENDING_TRANS_SHIFT           8
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_PERIDBG_SYSDATA_AXI4_64_RD_NO_PENDING_TRANS_MASK            0x00000100
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_PERIDBG_SYSDATA_AXI4_64_WR_NO_PENDING_TRANS_SHIFT           9
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_PERIDBG_SYSDATA_AXI4_64_WR_NO_PENDING_TRANS_MASK            0x00000200
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_PERI_TCUBIST_SYSDATA_AXI4_128_RD_NO_PENDING_TRANS_SHIFT     10
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_PERI_TCUBIST_SYSDATA_AXI4_128_RD_NO_PENDING_TRANS_MASK      0x00000400
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_PERI_TCUBIST_SYSDATA_AXI4_128_WR_NO_PENDING_TRANS_SHIFT     11
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_PERI_TCUBIST_SYSDATA_AXI4_128_WR_NO_PENDING_TRANS_MASK      0x00000800
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYS0_SYSDATA_NSP_128_RD_NO_PENDING_TRANS_SHIFT              12
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYS0_SYSDATA_NSP_128_RD_NO_PENDING_TRANS_MASK               0x00001000
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYS0_SYSDATA_NSP_128_WR_NO_PENDING_TRANS_SHIFT              13
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYS0_SYSDATA_NSP_128_WR_NO_PENDING_TRANS_MASK               0x00002000
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYS0_SYSDATA_NSP_64_RD_NO_PENDING_TRANS_SHIFT               14
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYS0_SYSDATA_NSP_64_RD_NO_PENDING_TRANS_MASK                0x00004000
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYS0_SYSDATA_NSP_64_WR_NO_PENDING_TRANS_SHIFT               15
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYS0_SYSDATA_NSP_64_WR_NO_PENDING_TRANS_MASK                0x00008000
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYS0_SYSDATA_RT_NSP_64_RD_NO_PENDING_TRANS_SHIFT            16
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYS0_SYSDATA_RT_NSP_64_RD_NO_PENDING_TRANS_MASK             0x00010000
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYS0_SYSDATA_RT_NSP_64_WR_NO_PENDING_TRANS_SHIFT            17
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYS0_SYSDATA_RT_NSP_64_WR_NO_PENDING_TRANS_MASK             0x00020000
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYS1_SYSDATA_NSP_128_RD_NO_PENDING_TRANS_SHIFT              18
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYS1_SYSDATA_NSP_128_RD_NO_PENDING_TRANS_MASK               0x00040000
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYS1_SYSDATA_NSP_128_WR_NO_PENDING_TRANS_SHIFT              19
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYS1_SYSDATA_NSP_128_WR_NO_PENDING_TRANS_MASK               0x00080000
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYS1_SYSDATA_RT_NSP_64_RD_NO_PENDING_TRANS_SHIFT            20
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYS1_SYSDATA_RT_NSP_64_RD_NO_PENDING_TRANS_MASK             0x00100000
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYS1_SYSDATA_RT_NSP_64_WR_NO_PENDING_TRANS_SHIFT            21
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYS1_SYSDATA_RT_NSP_64_WR_NO_PENDING_TRANS_MASK             0x00200000
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYSCFG_SYSDATA_CFG_NSP_32_RD_NO_PENDING_TRANS_SHIFT         22
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYSCFG_SYSDATA_CFG_NSP_32_RD_NO_PENDING_TRANS_MASK          0x00400000
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYSCFG_SYSDATA_CFG_NSP_32_WR_NO_PENDING_TRANS_SHIFT         23
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYSCFG_SYSDATA_CFG_NSP_32_WR_NO_PENDING_TRANS_MASK          0x00800000
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYSDATATBU_SYSDATA_AXI4_128_RD_NO_PENDING_TRANS_SHIFT       24
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYSDATATBU_SYSDATA_AXI4_128_RD_NO_PENDING_TRANS_MASK        0x01000000
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYSDATATBU_SYSDATA_AXI4_128_WR_NO_PENDING_TRANS_SHIFT       25
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYSDATATBU_SYSDATA_AXI4_128_WR_NO_PENDING_TRANS_MASK        0x02000000
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_XCTRLDDR_SYSDATA_AHBLITE_32_RD_NO_PENDING_TRANS_SHIFT       26
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_XCTRLDDR_SYSDATA_AHBLITE_32_RD_NO_PENDING_TRANS_MASK        0x04000000
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_XCTRLDDR_SYSDATA_AHBLITE_32_WR_NO_PENDING_TRANS_SHIFT       27
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_XCTRLDDR_SYSDATA_AHBLITE_32_WR_NO_PENDING_TRANS_MASK        0x08000000
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYSDATA_NOC_INI_NO_PENDING_TRANS_RESERVE0_SHIFT             28
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYSDATA_NOC_INI_NO_PENDING_TRANS_RESERVE0_MASK              0x10000000
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYSDATA_NOC_INI_NO_PENDING_TRANS_RESERVE1_SHIFT             29
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYSDATA_NOC_INI_NO_PENDING_TRANS_RESERVE1_MASK              0x20000000
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYSDATA_NOC_INI_NO_PENDING_TRANS_RESERVE2_SHIFT             30
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYSDATA_NOC_INI_NO_PENDING_TRANS_RESERVE2_MASK              0x40000000
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYSDATA_NOC_INI_NO_PENDING_TRANS_RESERVE3_SHIFT             31
#define PCTRL_SYSDATA_NOC_INI_NO_PENDING_TRANS_SYSDATA_NOC_INI_NO_PENDING_TRANS_RESERVE3_MASK              0x80000000
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS             0x1478
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_SYSDATATBU_AXI4_128_TGT_NO_PENDING_TRANS_SHIFT      0
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_SYSDATATBU_AXI4_128_TGT_NO_PENDING_TRANS_MASK       0x00000001
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_SYSNUB_NRT_AXI4_256_TGT_NO_PENDING_TRANS_SHIFT      1
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_SYSNUB_NRT_AXI4_256_TGT_NO_PENDING_TRANS_MASK       0x00000002
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_SYSNUB_RT_AXI4_256_TGT_NO_PENDING_TRANS_SHIFT       2
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_SYSNUB_RT_AXI4_256_TGT_NO_PENDING_TRANS_MASK        0x00000004
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_SERVICE_RD_NO_PENDING_TRANS_SHIFT               3
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_SERVICE_RD_NO_PENDING_TRANS_MASK                0x00000008
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_SERVICE_WR_NO_PENDING_TRANS_SHIFT               4
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_SERVICE_WR_NO_PENDING_TRANS_MASK                0x00000010
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE0_SHIFT             5
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE0_MASK              0x00000020
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE1_SHIFT             6
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE1_MASK              0x00000040
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE2_SHIFT             7
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE2_MASK              0x00000080
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE3_SHIFT             8
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE3_MASK              0x00000100
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE4_SHIFT             9
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE4_MASK              0x00000200
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE5_SHIFT             10
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE5_MASK              0x00000400
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE6_SHIFT             11
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE6_MASK              0x00000800
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE7_SHIFT             12
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE7_MASK              0x00001000
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE8_SHIFT             13
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE8_MASK              0x00002000
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE9_SHIFT             14
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE9_MASK              0x00004000
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE10_SHIFT            15
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE10_MASK             0x00008000
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE11_SHIFT            16
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE11_MASK             0x00010000
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE12_SHIFT            17
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE12_MASK             0x00020000
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE13_SHIFT            18
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE13_MASK             0x00040000
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE14_SHIFT            19
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE14_MASK             0x00080000
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE15_SHIFT            20
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE15_MASK             0x00100000
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE16_SHIFT            21
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE16_MASK             0x00200000
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE17_SHIFT            22
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE17_MASK             0x00400000
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE18_SHIFT            23
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE18_MASK             0x00800000
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE19_SHIFT            24
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE19_MASK             0x01000000
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE20_SHIFT            25
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE20_MASK             0x02000000
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE21_SHIFT            26
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE21_MASK             0x04000000
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE22_SHIFT            27
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE22_MASK             0x08000000
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE23_SHIFT            28
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE23_MASK             0x10000000
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE24_SHIFT            29
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE24_MASK             0x20000000
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE25_SHIFT            30
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE25_MASK             0x40000000
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE26_SHIFT            31
#define PCTRL_SYSDATA_NOC_TGT_NO_PENDING_TRANS_SYSDATA_NOC_TGT_NO_PENDING_TRANS_RESERVE26_MASK             0x80000000
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS              0x147c
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_CPU_SYSCFG_AXI4_64_INI_RD_NO_PENDING_TRANS_SHIFT             0
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_CPU_SYSCFG_AXI4_64_INI_RD_NO_PENDING_TRANS_MASK              0x00000001
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_CPU_SYSCFG_AXI4_64_INI_WR_NO_PENDING_TRANS_SHIFT             1
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_CPU_SYSCFG_AXI4_64_INI_WR_NO_PENDING_TRANS_MASK              0x00000002
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_DMATBU_SYSCFG_AXI4_64_INI_RD_NO_PENDING_TRANS_SHIFT          2
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_DMATBU_SYSCFG_AXI4_64_INI_RD_NO_PENDING_TRANS_MASK           0x00000004
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_DMATBU_SYSCFG_AXI4_64_INI_WR_NO_PENDING_TRANS_SHIFT          3
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_DMATBU_SYSCFG_AXI4_64_INI_WR_NO_PENDING_TRANS_MASK           0x00000008
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_M2NOC_SYSCFG_APB4_32_INI_RD_NO_PENDING_TRANS_SHIFT           4
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_M2NOC_SYSCFG_APB4_32_INI_RD_NO_PENDING_TRANS_MASK            0x00000010
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_M2NOC_SYSCFG_APB4_32_INI_WR_NO_PENDING_TRANS_SHIFT           5
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_M2NOC_SYSCFG_APB4_32_INI_WR_NO_PENDING_TRANS_MASK            0x00000020
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_NPUCFG_SYSCFG_AXI4_32_INI_RD_NO_PENDING_TRANS_SHIFT          6
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_NPUCFG_SYSCFG_AXI4_32_INI_RD_NO_PENDING_TRANS_MASK           0x00000040
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_NPUCFG_SYSCFG_AXI4_32_INI_WR_NO_PENDING_TRANS_SHIFT          7
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_NPUCFG_SYSCFG_AXI4_32_INI_WR_NO_PENDING_TRANS_MASK           0x00000080
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_PERIDBG_SYSCFG_APB4_32_INI_RD_NO_PENDING_TRANS_SHIFT         8
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_PERIDBG_SYSCFG_APB4_32_INI_RD_NO_PENDING_TRANS_MASK          0x00000100
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_PERIDBG_SYSCFG_APB4_32_INI_WR_NO_PENDING_TRANS_SHIFT         9
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_PERIDBG_SYSCFG_APB4_32_INI_WR_NO_PENDING_TRANS_MASK          0x00000200
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYS0_SYSCFG_NSP_64_INI_RD_NO_PENDING_TRANS_SHIFT             10
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYS0_SYSCFG_NSP_64_INI_RD_NO_PENDING_TRANS_MASK              0x00000400
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYS0_SYSCFG_NSP_64_INI_WR_NO_PENDING_TRANS_SHIFT             11
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYS0_SYSCFG_NSP_64_INI_WR_NO_PENDING_TRANS_MASK              0x00000800
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYS1_SYSCFG_NSP_32_INI_RD_NO_PENDING_TRANS_SHIFT             12
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYS1_SYSCFG_NSP_32_INI_RD_NO_PENDING_TRANS_MASK              0x00001000
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYS1_SYSCFG_NSP_32_INI_WR_NO_PENDING_TRANS_SHIFT             13
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYS1_SYSCFG_NSP_32_INI_WR_NO_PENDING_TRANS_MASK              0x00002000
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_XCTRLDDR_SYSCFG_AHBLITE_32_INI_RD_NO_PENDING_TRANS_SHIFT     14
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_XCTRLDDR_SYSCFG_AHBLITE_32_INI_RD_NO_PENDING_TRANS_MASK      0x00004000
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_XCTRLDDR_SYSCFG_AHBLITE_32_INI_WR_NO_PENDING_TRANS_SHIFT     15
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_XCTRLDDR_SYSCFG_AHBLITE_32_INI_WR_NO_PENDING_TRANS_MASK      0x00008000
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE0_SHIFT               16
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE0_MASK                0x00010000
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE1_SHIFT               17
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE1_MASK                0x00020000
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE2_SHIFT               18
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE2_MASK                0x00040000
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE3_SHIFT               19
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE3_MASK                0x00080000
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE4_SHIFT               20
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE4_MASK                0x00100000
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE5_SHIFT               21
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE5_MASK                0x00200000
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE6_SHIFT               22
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE6_MASK                0x00400000
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE7_SHIFT               23
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE7_MASK                0x00800000
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE8_SHIFT               24
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE8_MASK                0x01000000
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE9_SHIFT               25
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE9_MASK                0x02000000
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE10_SHIFT              26
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE10_MASK               0x04000000
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE11_SHIFT              27
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE11_MASK               0x08000000
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE12_SHIFT              28
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE12_MASK               0x10000000
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE13_SHIFT              29
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE13_MASK               0x20000000
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE14_SHIFT              30
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE14_MASK               0x40000000
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE15_SHIFT              31
#define PCTRL_SYSCFG_NOC_INI_NO_PENDING_TRANS_SYSCFG_NOC_INI_NO_PENDING_TRANS_RESERVE15_MASK               0x80000000
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS              0x1480
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_BROADCAST_MRPMPU_TGT_NO_PENDING_TRANS_SHIFT           0
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_BROADCAST_MRPMPU_TGT_NO_PENDING_TRANS_MASK            0x00000001
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_BROADCAST_UHAUSA_TGT_NO_PENDING_TRANS_SHIFT           1
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_BROADCAST_UHAUSA_TGT_NO_PENDING_TRANS_MASK            0x00000002
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_CFGSUBSYS_TGT_NO_PENDING_TRANS_SHIFT                  2
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_CFGSUBSYS_TGT_NO_PENDING_TRANS_MASK                   0x00000004
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_CPU_TGT_NO_PENDING_TRANS_SHIFT                        3
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_CPU_TGT_NO_PENDING_TRANS_MASK                         0x00000008
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_CSI_TGT_NO_PENDING_TRANS_SHIFT                        4
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_CSI_TGT_NO_PENDING_TRANS_MASK                         0x00000010
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_DMA_TGT_NO_PENDING_TRANS_SHIFT                        5
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_DMA_TGT_NO_PENDING_TRANS_MASK                         0x00000020
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_GPU_TGT_NO_PENDING_TRANS_SHIFT                        6
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_GPU_TGT_NO_PENDING_TRANS_MASK                         0x00000040
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_M1_TGT_NO_PENDING_TRANS_SHIFT                         7
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_M1_TGT_NO_PENDING_TRANS_MASK                          0x00000080
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_M2_TGT_NO_PENDING_TRANS_SHIFT                         8
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_M2_TGT_NO_PENDING_TRANS_MASK                          0x00000100
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_MFWPERI_TGT_NO_PENDING_TRANS_SHIFT                    9
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_MFWPERI_TGT_NO_PENDING_TRANS_MASK                     0x00000200
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_NOC_SERVICE_TGT_NO_PENDING_TRANS_SHIFT                10
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_NOC_SERVICE_TGT_NO_PENDING_TRANS_MASK                 0x00000400
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_NPU_TGT_NO_PENDING_TRANS_SHIFT                        11
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_NPU_TGT_NO_PENDING_TRANS_MASK                         0x00000800
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_PERIDBG_TGT_NO_PENDING_TRANS_SHIFT                    12
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_PERIDBG_TGT_NO_PENDING_TRANS_MASK                     0x00001000
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_PERISMMU_TGT_NO_PENDING_TRANS_SHIFT                   13
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_PERISMMU_TGT_NO_PENDING_TRANS_MASK                    0x00002000
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_SYS0_TGT_NO_PENDING_TRANS_SHIFT                       14
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_SYS0_TGT_NO_PENDING_TRANS_MASK                        0x00004000
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_SYS1_TGT_NO_PENDING_TRANS_SHIFT                       15
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_SYS1_TGT_NO_PENDING_TRANS_MASK                        0x00008000
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_SYSCUB_TGT_NO_PENDING_TRANS_SHIFT                     16
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_SYSCUB_TGT_NO_PENDING_TRANS_MASK                      0x00010000
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_SYSDATA_TGT_NO_PENDING_TRANS_SHIFT                    17
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_SYSDATA_TGT_NO_PENDING_TRANS_MASK                     0x00020000
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_XCTRLDDR_TGT_NO_PENDING_TRANS_SHIFT                   18
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_XCTRLDDR_TGT_NO_PENDING_TRANS_MASK                    0x00040000
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_NOC_TGT_NO_PENDING_TRANS_RESERVE0_SHIFT               19
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_NOC_TGT_NO_PENDING_TRANS_RESERVE0_MASK                0x00080000
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_NOC_TGT_NO_PENDING_TRANS_RESERVE1_SHIFT               20
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_NOC_TGT_NO_PENDING_TRANS_RESERVE1_MASK                0x00100000
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_NOC_TGT_NO_PENDING_TRANS_RESERVE2_SHIFT               21
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_NOC_TGT_NO_PENDING_TRANS_RESERVE2_MASK                0x00200000
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_NOC_TGT_NO_PENDING_TRANS_RESERVE3_SHIFT               22
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_NOC_TGT_NO_PENDING_TRANS_RESERVE3_MASK                0x00400000
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_NOC_TGT_NO_PENDING_TRANS_RESERVE4_SHIFT               23
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_NOC_TGT_NO_PENDING_TRANS_RESERVE4_MASK                0x00800000
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_NOC_TGT_NO_PENDING_TRANS_RESERVE5_SHIFT               24
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_NOC_TGT_NO_PENDING_TRANS_RESERVE5_MASK                0x01000000
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_NOC_TGT_NO_PENDING_TRANS_RESERVE6_SHIFT               25
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_NOC_TGT_NO_PENDING_TRANS_RESERVE6_MASK                0x02000000
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_NOC_TGT_NO_PENDING_TRANS_RESERVE7_SHIFT               26
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_NOC_TGT_NO_PENDING_TRANS_RESERVE7_MASK                0x04000000
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_NOC_TGT_NO_PENDING_TRANS_RESERVE8_SHIFT               27
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_NOC_TGT_NO_PENDING_TRANS_RESERVE8_MASK                0x08000000
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_NOC_TGT_NO_PENDING_TRANS_RESERVE9_SHIFT               28
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_NOC_TGT_NO_PENDING_TRANS_RESERVE9_MASK                0x10000000
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_NOC_TGT_NO_PENDING_TRANS_RESERVE10_SHIFT              29
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_NOC_TGT_NO_PENDING_TRANS_RESERVE10_MASK               0x20000000
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_NOC_TGT_NO_PENDING_TRANS_RESERVE11_SHIFT              30
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_NOC_TGT_NO_PENDING_TRANS_RESERVE11_MASK               0x40000000
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_NOC_TGT_NO_PENDING_TRANS_RESERVE12_SHIFT              31
#define PCTRL_SYSCFG_NOC_TGT_NO_PENDING_TRANS_SYSCFG_NOC_TGT_NO_PENDING_TRANS_RESERVE12_MASK               0x80000000
#define PCTRL_ISP_NOC_TGT_TIMEOUT_PCTRL                    0x1484
#define PCTRL_ISP_NOC_TGT_TIMEOUT_PCTRL_TMO_ISPSS_M2NOC_APB4_32_SHIFT                                      0
#define PCTRL_ISP_NOC_TGT_TIMEOUT_PCTRL_TMO_ISPSS_M2NOC_APB4_32_MASK                                       0x00000001
#define PCTRL_ISP_NOC_TGT_TIMEOUT_PCTRL_TMO_ISP_TBURT_DATA_AXI4_128_W_SHIFT                                1
#define PCTRL_ISP_NOC_TGT_TIMEOUT_PCTRL_TMO_ISP_TBURT_DATA_AXI4_128_W_MASK                                 0x00000002
#define PCTRL_ISP_NOC_TGT_TIMEOUT_PCTRL_TMO_ISP_TBURT_DATA_AXI4_128_R_SHIFT                                2
#define PCTRL_ISP_NOC_TGT_TIMEOUT_PCTRL_TMO_ISP_TBURT_DATA_AXI4_128_R_MASK                                 0x00000004
#define PCTRL_ISP_NOC_TGT_TIMEOUT_PCTRL_TMO_ISP_TBUNM1_DATA_AXI4_128_W_SHIFT                               3
#define PCTRL_ISP_NOC_TGT_TIMEOUT_PCTRL_TMO_ISP_TBUNM1_DATA_AXI4_128_W_MASK                                0x00000008
#define PCTRL_ISP_NOC_TGT_TIMEOUT_PCTRL_TMO_ISP_TBUNM1_DATA_AXI4_128_R_SHIFT                               4
#define PCTRL_ISP_NOC_TGT_TIMEOUT_PCTRL_TMO_ISP_TBUNM1_DATA_AXI4_128_R_MASK                                0x00000010
#define PCTRL_ISP_NOC_TGT_TIMEOUT_PCTRL_TMO_ISP_TBUNM0_DATA_AXI4_128_W_SHIFT                               5
#define PCTRL_ISP_NOC_TGT_TIMEOUT_PCTRL_TMO_ISP_TBUNM0_DATA_AXI4_128_W_MASK                                0x00000020
#define PCTRL_ISP_NOC_TGT_TIMEOUT_PCTRL_TMO_ISP_TBUNM0_DATA_AXI4_128_R_SHIFT                               6
#define PCTRL_ISP_NOC_TGT_TIMEOUT_PCTRL_TMO_ISP_TBUNM0_DATA_AXI4_128_R_MASK                                0x00000040
#define PCTRL_ISP_NOC_TGT_TIMEOUT_PCTRL_TMO_ISP_ROUTER_CFG_AXI4_32_SHIFT                                   7
#define PCTRL_ISP_NOC_TGT_TIMEOUT_PCTRL_TMO_ISP_ROUTER_CFG_AXI4_32_MASK                                    0x00000080
#define PCTRL_ISP_NOC_TGT_TIMEOUT_PCTRL_TMO_ISP_NOC_SERVICE_SHIFT                                          8
#define PCTRL_ISP_NOC_TGT_TIMEOUT_PCTRL_TMO_ISP_NOC_SERVICE_MASK                                           0x00000100
#define PCTRL_ISP_NOC_TGT_TIMEOUT_PCTRL_TMO_ISP_MCUSS_CFG_AXI4_32_SHIFT                                    9
#define PCTRL_ISP_NOC_TGT_TIMEOUT_PCTRL_TMO_ISP_MCUSS_CFG_AXI4_32_MASK                                     0x00000200
#define PCTRL_ISP_NOC_TGT_TIMEOUT_PCTRL_TMO_ISP_DCDR_APB4_32_SHIFT                                         10
#define PCTRL_ISP_NOC_TGT_TIMEOUT_PCTRL_TMO_ISP_DCDR_APB4_32_MASK                                          0x00000400
#define PCTRL_ISP_NOC_TGT_TIMEOUT_PCTRL_TMO_ISP_CSI_APB4_32_SHIFT                                          11
#define PCTRL_ISP_NOC_TGT_TIMEOUT_PCTRL_TMO_ISP_CSI_APB4_32_MASK                                           0x00000800
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL           0x1488
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_PE_STASH_WR_NO_PENDING_TRANS_SHIFT                    0
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_PE_STASH_WR_NO_PENDING_TRANS_MASK                     0x00000001
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_PE_P1_WR_NO_PENDING_TRANS_SHIFT                       1
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_PE_P1_WR_NO_PENDING_TRANS_MASK                        0x00000002
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_PE_P1_RD_NO_PENDING_TRANS_SHIFT                       2
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_PE_P1_RD_NO_PENDING_TRANS_MASK                        0x00000004
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_PE_P0_WR_NO_PENDING_TRANS_SHIFT                       3
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_PE_P0_WR_NO_PENDING_TRANS_MASK                        0x00000008
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_PE_P0_RD_NO_PENDING_TRANS_SHIFT                       4
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_PE_P0_RD_NO_PENDING_TRANS_MASK                        0x00000010
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_MCUSS_ISP_CFG_WR_NO_PENDING_TRANS_SHIFT               5
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_MCUSS_ISP_CFG_WR_NO_PENDING_TRANS_MASK                0x00000020
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_MCUSS_ISP_CFG_RD_NO_PENDING_TRANS_SHIFT               6
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_MCUSS_ISP_CFG_RD_NO_PENDING_TRANS_MASK                0x00000040
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_M2SUB_ISPSS_WR_NO_PENDING_TRANS_SHIFT                 7
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_M2SUB_ISPSS_WR_NO_PENDING_TRANS_MASK                  0x00000080
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_M2SUB_ISPSS_RD_NO_PENDING_TRANS_SHIFT                 8
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_M2SUB_ISPSS_RD_NO_PENDING_TRANS_MASK                  0x00000100
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_GPDMA_WR_NO_PENDING_TRANS_SHIFT                       9
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_GPDMA_WR_NO_PENDING_TRANS_MASK                        0x00000200
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_GPDMA_RD_NO_PENDING_TRANS_SHIFT                       10
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_GPDMA_RD_NO_PENDING_TRANS_MASK                        0x00000400
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_FERT_WR_NO_PENDING_TRANS_SHIFT                        11
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_FERT_WR_NO_PENDING_TRANS_MASK                         0x00000800
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_FERT_RD_NO_PENDING_TRANS_SHIFT                        12
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_FERT_RD_NO_PENDING_TRANS_MASK                         0x00001000
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_FEHR1_WR_NO_PENDING_TRANS_SHIFT                       13
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_FEHR1_WR_NO_PENDING_TRANS_MASK                        0x00002000
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_FEHR0_WR_NO_PENDING_TRANS_SHIFT                       14
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_FEHR0_WR_NO_PENDING_TRANS_MASK                        0x00004000
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_FEHD_WR_NO_PENDING_TRANS_SHIFT                        15
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_FEHD_WR_NO_PENDING_TRANS_MASK                         0x00008000
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_CVELA_STASH_WR_NO_PENDING_TRANS_SHIFT                 16
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_CVELA_STASH_WR_NO_PENDING_TRANS_MASK                  0x00010000
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_CVELA_WR_NO_PENDING_TRANS_SHIFT                       17
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_CVELA_WR_NO_PENDING_TRANS_MASK                        0x00020000
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_CVELA_RD_NO_PENDING_TRANS_SHIFT                       18
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_CVELA_RD_NO_PENDING_TRANS_MASK                        0x00040000
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_CVEGA_STASH_WR_NO_PENDING_TRANS_SHIFT                 19
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_CVEGA_STASH_WR_NO_PENDING_TRANS_MASK                  0x00080000
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_CVEGA_WR_NO_PENDING_TRANS_SHIFT                       20
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_CVEGA_WR_NO_PENDING_TRANS_MASK                        0x00100000
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_CVEGA_RD_NO_PENDING_TRANS_SHIFT                       21
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_CVEGA_RD_NO_PENDING_TRANS_MASK                        0x00200000
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_CMDMA_WR_NO_PENDING_TRANS_SHIFT                       22
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_CMDMA_WR_NO_PENDING_TRANS_MASK                        0x00400000
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_CMDMA_RD_NO_PENDING_TRANS_SHIFT                       23
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_CMDMA_RD_NO_PENDING_TRANS_MASK                        0x00800000
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_CMDMA_CFG_WR_NO_PENDING_TRANS_SHIFT                   24
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_CMDMA_CFG_WR_NO_PENDING_TRANS_MASK                    0x01000000
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_CMDMA_CFG_RD_NO_PENDING_TRANS_SHIFT                   25
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_CMDMA_CFG_RD_NO_PENDING_TRANS_MASK                    0x02000000
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_BE_STASH_WR_NO_PENDING_TRANS_SHIFT                    26
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_BE_STASH_WR_NO_PENDING_TRANS_MASK                     0x04000000
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_BE_P1_WR_NO_PENDING_TRANS_SHIFT                       27
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_BE_P1_WR_NO_PENDING_TRANS_MASK                        0x08000000
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_BE_P1_RD_NO_PENDING_TRANS_SHIFT                       28
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_BE_P1_RD_NO_PENDING_TRANS_MASK                        0x10000000
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_BE_P0_WR_NO_PENDING_TRANS_SHIFT                       29
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_BE_P0_WR_NO_PENDING_TRANS_MASK                        0x20000000
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_BE_P0_RD_NO_PENDING_TRANS_SHIFT                       30
#define PCTRL_ISP_NOC_INI_NO_PENDING_TRANS_PCTRL_INI_BE_P0_RD_NO_PENDING_TRANS_MASK                        0x40000000
#define PCTRL_ISP_NOC_TGT_NO_PENDING_TRANS_PCTRL           0x148c
#define PCTRL_ISP_NOC_TGT_NO_PENDING_TRANS_PCTRL_TGT_ISPSS_M2NOC_NO_PENDING_TRANS_SHIFT                    0
#define PCTRL_ISP_NOC_TGT_NO_PENDING_TRANS_PCTRL_TGT_ISPSS_M2NOC_NO_PENDING_TRANS_MASK                     0x00000001
#define PCTRL_ISP_NOC_TGT_NO_PENDING_TRANS_PCTRL_TGT_ISP_TBURT_WR_NO_PENDIN_TRANS_SHIFT                    1
#define PCTRL_ISP_NOC_TGT_NO_PENDING_TRANS_PCTRL_TGT_ISP_TBURT_WR_NO_PENDIN_TRANS_MASK                     0x00000002
#define PCTRL_ISP_NOC_TGT_NO_PENDING_TRANS_PCTRL_TGT_ISP_TBURT_RD_NO_PENDIN_TRANS_SHIFT                    2
#define PCTRL_ISP_NOC_TGT_NO_PENDING_TRANS_PCTRL_TGT_ISP_TBURT_RD_NO_PENDIN_TRANS_MASK                     0x00000004
#define PCTRL_ISP_NOC_TGT_NO_PENDING_TRANS_PCTRL_TGT_ISP_TBUNM1_WR_NO_PENDIN_TRANS_SHIFT                   3
#define PCTRL_ISP_NOC_TGT_NO_PENDING_TRANS_PCTRL_TGT_ISP_TBUNM1_WR_NO_PENDIN_TRANS_MASK                    0x00000008
#define PCTRL_ISP_NOC_TGT_NO_PENDING_TRANS_PCTRL_TGT_ISP_TBUNM1_RD_NO_PENDIN_TRANS_SHIFT                   4
#define PCTRL_ISP_NOC_TGT_NO_PENDING_TRANS_PCTRL_TGT_ISP_TBUNM1_RD_NO_PENDIN_TRANS_MASK                    0x00000010
#define PCTRL_ISP_NOC_TGT_NO_PENDING_TRANS_PCTRL_TGT_ISP_TBUNM0_WR_NO_PENDIN_TRANS_SHIFT                   5
#define PCTRL_ISP_NOC_TGT_NO_PENDING_TRANS_PCTRL_TGT_ISP_TBUNM0_WR_NO_PENDIN_TRANS_MASK                    0x00000020
#define PCTRL_ISP_NOC_TGT_NO_PENDING_TRANS_PCTRL_TGT_ISP_TBUNM0_RD_NO_PENDIN_TRANS_SHIFT                   6
#define PCTRL_ISP_NOC_TGT_NO_PENDING_TRANS_PCTRL_TGT_ISP_TBUNM0_RD_NO_PENDIN_TRANS_MASK                    0x00000040
#define PCTRL_ISP_NOC_TGT_NO_PENDING_TRANS_PCTRL_TGT_ISP_ROUTER_NO_PENDING_TRANS_SHIFT                     7
#define PCTRL_ISP_NOC_TGT_NO_PENDING_TRANS_PCTRL_TGT_ISP_ROUTER_NO_PENDING_TRANS_MASK                      0x00000080
#define PCTRL_ISP_NOC_TGT_NO_PENDING_TRANS_PCTRL_TGT_ISP_NOC_SERVICE_WR_NO_PENDING_TRANS_SHIFT             8
#define PCTRL_ISP_NOC_TGT_NO_PENDING_TRANS_PCTRL_TGT_ISP_NOC_SERVICE_WR_NO_PENDING_TRANS_MASK              0x00000100
#define PCTRL_ISP_NOC_TGT_NO_PENDING_TRANS_PCTRL_TGT_ISP_NOC_SERVICE_RD_NO_PENDING_TRANS_SHIFT             9
#define PCTRL_ISP_NOC_TGT_NO_PENDING_TRANS_PCTRL_TGT_ISP_NOC_SERVICE_RD_NO_PENDING_TRANS_MASK              0x00000200
#define PCTRL_ISP_NOC_TGT_NO_PENDING_TRANS_PCTRL_TGT_ISP_MCUSS_NO_PENDING_TRANS_SHIFT                      10
#define PCTRL_ISP_NOC_TGT_NO_PENDING_TRANS_PCTRL_TGT_ISP_MCUSS_NO_PENDING_TRANS_MASK                       0x00000400
#define PCTRL_ISP_NOC_TGT_NO_PENDING_TRANS_PCTRL_TGT_ISP_DCDR_NO_PENDING_TRANS_SHIFT                       11
#define PCTRL_ISP_NOC_TGT_NO_PENDING_TRANS_PCTRL_TGT_ISP_DCDR_NO_PENDING_TRANS_MASK                        0x00000800
#define PCTRL_ISP_NOC_TGT_NO_PENDING_TRANS_PCTRL_TGT_ISP_CSI_NO_PENDING_TRANS_SHIFT                        12
#define PCTRL_ISP_NOC_TGT_NO_PENDING_TRANS_PCTRL_TGT_ISP_CSI_NO_PENDING_TRANS_MASK                         0x00001000
#define PCTRL_ISP_MCU_NOC_TGT_TIMEOUT_PCTRL                0x1490
#define PCTRL_ISP_MCU_NOC_TGT_TIMEOUT_PCTRL_TMO_MCUSS_ISP_CFG_AXI4_32_SHIFT                                0
#define PCTRL_ISP_MCU_NOC_TGT_TIMEOUT_PCTRL_TMO_MCUSS_ISP_CFG_AXI4_32_MASK                                 0x00000001
#define PCTRL_ISP_MCU_NOC_TGT_TIMEOUT_PCTRL_TMO_ISPMCU_MCU_UB_AXI4_64_SHIFT                                1
#define PCTRL_ISP_MCU_NOC_TGT_TIMEOUT_PCTRL_TMO_ISPMCU_MCU_UB_AXI4_64_MASK                                 0x00000002
#define PCTRL_ISP_MCU_NOC_TGT_TIMEOUT_PCTRL_TMO_ISPMCU_MCU_ACELS_AXI4_128_SHIFT                            2
#define PCTRL_ISP_MCU_NOC_TGT_TIMEOUT_PCTRL_TMO_ISPMCU_MCU_ACELS_AXI4_128_MASK                             0x00000004
#define PCTRL_ISP_MCU_NOC_TGT_TIMEOUT_PCTRL_TMO_ISPMCU_DCDR_APB4_32_SHIFT                                  3
#define PCTRL_ISP_MCU_NOC_TGT_TIMEOUT_PCTRL_TMO_ISPMCU_DCDR_APB4_32_MASK                                   0x00000008
#define PCTRL_ISP_MCU_NOC_TGT_TIMEOUT_PCTRL_TMO_ISP_MCU_NOC_SERVICE_SHIFT                                  4
#define PCTRL_ISP_MCU_NOC_TGT_TIMEOUT_PCTRL_TMO_ISP_MCU_NOC_SERVICE_MASK                                   0x00000010
#define PCTRL_ISP_MCU_NOC_NO_PENDING_TRANS_PCTRL           0x1494
#define PCTRL_ISP_MCU_NOC_NO_PENDING_TRANS_PCTRL_TGT_MCUSS_ISP_CFG_NO_PENDING_TRANS_SHIFT                  0
#define PCTRL_ISP_MCU_NOC_NO_PENDING_TRANS_PCTRL_TGT_MCUSS_ISP_CFG_NO_PENDING_TRANS_MASK                   0x00000001
#define PCTRL_ISP_MCU_NOC_NO_PENDING_TRANS_PCTRL_TGT_MCU_UB_NO_PENDING_TRANS_SHIFT                         1
#define PCTRL_ISP_MCU_NOC_NO_PENDING_TRANS_PCTRL_TGT_MCU_UB_NO_PENDING_TRANS_MASK                          0x00000002
#define PCTRL_ISP_MCU_NOC_NO_PENDING_TRANS_PCTRL_TGT_MCU_ACELS_NO_PENDING_TRANS_SHIFT                      2
#define PCTRL_ISP_MCU_NOC_NO_PENDING_TRANS_PCTRL_TGT_MCU_ACELS_NO_PENDING_TRANS_MASK                       0x00000004
#define PCTRL_ISP_MCU_NOC_NO_PENDING_TRANS_PCTRL_TGT_ISP_MCU_DCDR_NO_PENDING_TRANS_SHIFT                   3
#define PCTRL_ISP_MCU_NOC_NO_PENDING_TRANS_PCTRL_TGT_ISP_MCU_DCDR_NO_PENDING_TRANS_MASK                    0x00000008
#define PCTRL_ISP_MCU_NOC_NO_PENDING_TRANS_PCTRL_TGT_ISP_MCU_NOC_SERVICE_WR_NO_PENDING_TRANS_SHIFT         4
#define PCTRL_ISP_MCU_NOC_NO_PENDING_TRANS_PCTRL_TGT_ISP_MCU_NOC_SERVICE_WR_NO_PENDING_TRANS_MASK          0x00000010
#define PCTRL_ISP_MCU_NOC_NO_PENDING_TRANS_PCTRL_TGT_ISP_MCU_NOC_SERVICE_RD_NO_PENDING_TRANS_SHIFT         5
#define PCTRL_ISP_MCU_NOC_NO_PENDING_TRANS_PCTRL_TGT_ISP_MCU_NOC_SERVICE_RD_NO_PENDING_TRANS_MASK          0x00000020
#define PCTRL_ISP_MCU_NOC_NO_PENDING_TRANS_PCTRL_INI_MCU_SPP_WR_NO_PENDING_TRANS_SHIFT                     6
#define PCTRL_ISP_MCU_NOC_NO_PENDING_TRANS_PCTRL_INI_MCU_SPP_WR_NO_PENDING_TRANS_MASK                      0x00000040
#define PCTRL_ISP_MCU_NOC_NO_PENDING_TRANS_PCTRL_INI_MCU_SPP_RD_NO_PENDING_TRANS_SHIFT                     7
#define PCTRL_ISP_MCU_NOC_NO_PENDING_TRANS_PCTRL_INI_MCU_SPP_RD_NO_PENDING_TRANS_MASK                      0x00000080
#define PCTRL_ISP_MCU_NOC_NO_PENDING_TRANS_PCTRL_INI_ISP_MCUSS_WR_NO_PENDING_TRANS_SHIFT                   8
#define PCTRL_ISP_MCU_NOC_NO_PENDING_TRANS_PCTRL_INI_ISP_MCUSS_WR_NO_PENDING_TRANS_MASK                    0x00000100
#define PCTRL_ISP_MCU_NOC_NO_PENDING_TRANS_PCTRL_INI_ISP_MCUSS_RD_NO_PENDING_TRANS_SHIFT                   9
#define PCTRL_ISP_MCU_NOC_NO_PENDING_TRANS_PCTRL_INI_ISP_MCUSS_RD_NO_PENDING_TRANS_MASK                    0x00000200
#define PCTRL_ISP_MCU_NOC_NO_PENDING_TRANS_PCTRL_INI_DJTAG_WR_NO_PENDING_TRANS_SHIFT                       10
#define PCTRL_ISP_MCU_NOC_NO_PENDING_TRANS_PCTRL_INI_DJTAG_WR_NO_PENDING_TRANS_MASK                        0x00000400
#define PCTRL_ISP_MCU_NOC_NO_PENDING_TRANS_PCTRL_INI_DJTAG_RD_NO_PENDING_TRANS_SHIFT                       11
#define PCTRL_ISP_MCU_NOC_NO_PENDING_TRANS_PCTRL_INI_DJTAG_RD_NO_PENDING_TRANS_MASK                        0x00000800
#define PCTRL_VENC_NOC_TGT_TIMEOUT_PCTRL                   0x1498
#define PCTRL_VENC_NOC_TGT_TIMEOUT_PCTRL_TMO_VENC_M2_DATA_AXI4_256_W_SHIFT                                 0
#define PCTRL_VENC_NOC_TGT_TIMEOUT_PCTRL_TMO_VENC_M2_DATA_AXI4_256_W_MASK                                  0x00000001
#define PCTRL_VENC_NOC_TGT_TIMEOUT_PCTRL_TMO_VENC_M2_DATA_AXI4_256_R_SHIFT                                 1
#define PCTRL_VENC_NOC_TGT_TIMEOUT_PCTRL_TMO_VENC_M2_DATA_AXI4_256_R_MASK                                  0x00000002
#define PCTRL_VENC_NOC_TGT_TIMEOUT_PCTRL_TMO_VENC_NOC_SERVICE_SHIFT                                        2
#define PCTRL_VENC_NOC_TGT_TIMEOUT_PCTRL_TMO_VENC_NOC_SERVICE_MASK                                         0x00000004
#define PCTRL_VENC_NOC_NO_PENDING_TRANS_PCTRL              0x149c
#define PCTRL_VENC_NOC_NO_PENDING_TRANS_PCTRL_TGT_VENC_M2_WR_NO_PENDING_TRANS_SHIFT                        0
#define PCTRL_VENC_NOC_NO_PENDING_TRANS_PCTRL_TGT_VENC_M2_WR_NO_PENDING_TRANS_MASK                         0x00000001
#define PCTRL_VENC_NOC_NO_PENDING_TRANS_PCTRL_TGT_VENC_M2_RD_NO_PENDING_TRANS_SHIFT                        1
#define PCTRL_VENC_NOC_NO_PENDING_TRANS_PCTRL_TGT_VENC_M2_RD_NO_PENDING_TRANS_MASK                         0x00000002
#define PCTRL_VENC_NOC_NO_PENDING_TRANS_PCTRL_TGT_VENC_NOC_SERVICE_WR_NO_PENDING_TRANS_SHIFT               2
#define PCTRL_VENC_NOC_NO_PENDING_TRANS_PCTRL_TGT_VENC_NOC_SERVICE_WR_NO_PENDING_TRANS_MASK                0x00000004
#define PCTRL_VENC_NOC_NO_PENDING_TRANS_PCTRL_TGT_VENC_NOC_SERVICE_RD_NO_PENDING_TRANS_SHIFT               3
#define PCTRL_VENC_NOC_NO_PENDING_TRANS_PCTRL_TGT_VENC_NOC_SERVICE_RD_NO_PENDING_TRANS_MASK                0x00000008
#define PCTRL_VENC_NOC_NO_PENDING_TRANS_PCTRL_INI_VENC_DCDR_WR_NO_PENDING_TRANS_SHIFT                      4
#define PCTRL_VENC_NOC_NO_PENDING_TRANS_PCTRL_INI_VENC_DCDR_WR_NO_PENDING_TRANS_MASK                       0x00000010
#define PCTRL_VENC_NOC_NO_PENDING_TRANS_PCTRL_INI_VENC_DCDR_RD_NO_PENDING_TRANS_SHIFT                      5
#define PCTRL_VENC_NOC_NO_PENDING_TRANS_PCTRL_INI_VENC_DCDR_RD_NO_PENDING_TRANS_MASK                       0x00000020
#define PCTRL_VENC_NOC_NO_PENDING_TRANS_PCTRL_INI_VENC_P1_WR_NO_PENDING_TRANS_SHIFT                        6
#define PCTRL_VENC_NOC_NO_PENDING_TRANS_PCTRL_INI_VENC_P1_WR_NO_PENDING_TRANS_MASK                         0x00000040
#define PCTRL_VENC_NOC_NO_PENDING_TRANS_PCTRL_INI_VENC_P1_RD_NO_PENDING_TRANS_SHIFT                        7
#define PCTRL_VENC_NOC_NO_PENDING_TRANS_PCTRL_INI_VENC_P1_RD_NO_PENDING_TRANS_MASK                         0x00000080
#define PCTRL_VENC_NOC_NO_PENDING_TRANS_PCTRL_INI_VENC_P0_WR_NO_PENDING_TRANS_SHIFT                        8
#define PCTRL_VENC_NOC_NO_PENDING_TRANS_PCTRL_INI_VENC_P0_WR_NO_PENDING_TRANS_MASK                         0x00000100
#define PCTRL_VENC_NOC_NO_PENDING_TRANS_PCTRL_INI_VENC_P0_RD_NO_PENDING_TRANS_SHIFT                        9
#define PCTRL_VENC_NOC_NO_PENDING_TRANS_PCTRL_INI_VENC_P0_RD_NO_PENDING_TRANS_MASK                         0x00000200
#define PCTRL_MEDIA2_NOC_TGT_TIMEOUT_PCTRL                 0x14a0
#define PCTRL_MEDIA2_NOC_TGT_TIMEOUT_PCTRL_TMO_M2NOC_SYSCFG_APB4_32_SHIFT                                  0
#define PCTRL_MEDIA2_NOC_TGT_TIMEOUT_PCTRL_TMO_M2NOC_SYSCFG_APB4_32_MASK                                   0x00000001
#define PCTRL_MEDIA2_NOC_TGT_TIMEOUT_PCTRL_TMO_M2NOC_M2SUB_APB4_32_SHIFT                                   1
#define PCTRL_MEDIA2_NOC_TGT_TIMEOUT_PCTRL_TMO_M2NOC_M2SUB_APB4_32_MASK                                    0x00000002
#define PCTRL_MEDIA2_NOC_TGT_TIMEOUT_PCTRL_TMO_M2NOC_M2NUB_RT1_AXI4_256_W_SHIFT                            2
#define PCTRL_MEDIA2_NOC_TGT_TIMEOUT_PCTRL_TMO_M2NOC_M2NUB_RT1_AXI4_256_W_MASK                             0x00000004
#define PCTRL_MEDIA2_NOC_TGT_TIMEOUT_PCTRL_TMO_M2NOC_M2NUB_RT1_AXI4_256_R_SHIFT                            3
#define PCTRL_MEDIA2_NOC_TGT_TIMEOUT_PCTRL_TMO_M2NOC_M2NUB_RT1_AXI4_256_R_MASK                             0x00000008
#define PCTRL_MEDIA2_NOC_TGT_TIMEOUT_PCTRL_TMO_M2NOC_M2NUB_RT0_AXI4_256_W_SHIFT                            4
#define PCTRL_MEDIA2_NOC_TGT_TIMEOUT_PCTRL_TMO_M2NOC_M2NUB_RT0_AXI4_256_W_MASK                             0x00000010
#define PCTRL_MEDIA2_NOC_TGT_TIMEOUT_PCTRL_TMO_M2NOC_M2NUB_RT0_AXI4_256_R_SHIFT                            5
#define PCTRL_MEDIA2_NOC_TGT_TIMEOUT_PCTRL_TMO_M2NOC_M2NUB_RT0_AXI4_256_R_MASK                             0x00000020
#define PCTRL_MEDIA2_NOC_TGT_TIMEOUT_PCTRL_TMO_M2NOC_M2NUB_NRT1_AXI4_256_W_SHIFT                           6
#define PCTRL_MEDIA2_NOC_TGT_TIMEOUT_PCTRL_TMO_M2NOC_M2NUB_NRT1_AXI4_256_W_MASK                            0x00000040
#define PCTRL_MEDIA2_NOC_TGT_TIMEOUT_PCTRL_TMO_M2NOC_M2NUB_NRT1_AXI4_256_R_SHIFT                           7
#define PCTRL_MEDIA2_NOC_TGT_TIMEOUT_PCTRL_TMO_M2NOC_M2NUB_NRT1_AXI4_256_R_MASK                            0x00000080
#define PCTRL_MEDIA2_NOC_TGT_TIMEOUT_PCTRL_TMO_M2NOC_M2NUB_NRT0_AXI4_256_W_SHIFT                           8
#define PCTRL_MEDIA2_NOC_TGT_TIMEOUT_PCTRL_TMO_M2NOC_M2NUB_NRT0_AXI4_256_W_MASK                            0x00000100
#define PCTRL_MEDIA2_NOC_TGT_TIMEOUT_PCTRL_TMO_M2NOC_M2NUB_NRT0_AXI4_256_R_SHIFT                           9
#define PCTRL_MEDIA2_NOC_TGT_TIMEOUT_PCTRL_TMO_M2NOC_M2NUB_NRT0_AXI4_256_R_MASK                            0x00000200
#define PCTRL_MEDIA2_NOC_TGT_TIMEOUT_PCTRL_TMO_MEDIA2_NOC_SERVICE_SHIFT                                    10
#define PCTRL_MEDIA2_NOC_TGT_TIMEOUT_PCTRL_TMO_MEDIA2_NOC_SERVICE_MASK                                     0x00000400
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL            0x14a4
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_TGT_M2NOC_SYSCFG_NO_PENDING_TRANS_SHIFT                    0
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_TGT_M2NOC_SYSCFG_NO_PENDING_TRANS_MASK                     0x00000001
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_TGT_M2NOC_M2SUB_NO_PENDING_TRANS_SHIFT                     1
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_TGT_M2NOC_M2SUB_NO_PENDING_TRANS_MASK                      0x00000002
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_TGT_M2_NUB_RT1_WR_NO_PENDING_TRANS_SHIFT                   2
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_TGT_M2_NUB_RT1_WR_NO_PENDING_TRANS_MASK                    0x00000004
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_TGT_M2_NUB_RT1_RD_NO_PENDING_TRANS_SHIFT                   3
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_TGT_M2_NUB_RT1_RD_NO_PENDING_TRANS_MASK                    0x00000008
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_TGT_M2_NUB_RT0_WR_NO_PENDING_TRANS_SHIFT                   4
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_TGT_M2_NUB_RT0_WR_NO_PENDING_TRANS_MASK                    0x00000010
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_TGT_M2_NUB_RT0_RD_NO_PENDING_TRANS_SHIFT                   5
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_TGT_M2_NUB_RT0_RD_NO_PENDING_TRANS_MASK                    0x00000020
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_TGT_M2_NUB_NRT1_WR_NO_PENDING_TRANS_SHIFT                  6
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_TGT_M2_NUB_NRT1_WR_NO_PENDING_TRANS_MASK                   0x00000040
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_TGT_M2_NUB_NRT1_RD_NO_PENDING_TRANS_SHIFT                  7
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_TGT_M2_NUB_NRT1_RD_NO_PENDING_TRANS_MASK                   0x00000080
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_TGT_M2_NUB_NRT0_WR_NO_PENDING_TRANS_SHIFT                  8
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_TGT_M2_NUB_NRT0_WR_NO_PENDING_TRANS_MASK                   0x00000100
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_TGT_M2_NUB_NRT0_RD_NO_PENDING_TRANS_SHIFT                  9
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_TGT_M2_NUB_NRT0_RD_NO_PENDING_TRANS_MASK                   0x00000200
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_TGT_MEDIA2_NOC_SERVICE_WR_NO_PENDING_TRANS_SHIFT           10
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_TGT_MEDIA2_NOC_SERVICE_WR_NO_PENDING_TRANS_MASK            0x00000400
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_TGT_MEDIA2_NOC_SERVICE_RD_NO_PENDING_TRANS_SHIFT           11
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_TGT_MEDIA2_NOC_SERVICE_RD_NO_PENDING_TRANS_MASK            0x00000800
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_VENC_WR_NO_PENDING_TRANS_SHIFT                         12
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_VENC_WR_NO_PENDING_TRANS_MASK                          0x00001000
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_VENC_RD_NO_PENDING_TRANS_SHIFT                         13
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_VENC_RD_NO_PENDING_TRANS_MASK                          0x00002000
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_M2_TCUBIST_WR_NO_PENDING_TRANS_SHIFT                   14
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_M2_TCUBIST_WR_NO_PENDING_TRANS_MASK                    0x00004000
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_M2_TCUBIST_RD_NO_PENDING_TRANS_SHIFT                   15
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_M2_TCUBIST_RD_NO_PENDING_TRANS_MASK                    0x00008000
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_TBURT_WR_NO_PENDING_TRANS_SHIFT                        16
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_TBURT_WR_NO_PENDING_TRANS_MASK                         0x00010000
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_TBURT_RD_NO_PENDING_TRANS_SHIFT                        17
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_TBURT_RD_NO_PENDING_TRANS_MASK                         0x00020000
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_TBUNM1_WR_NO_PENDING_TRANS_SHIFT                       18
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_TBUNM1_WR_NO_PENDING_TRANS_MASK                        0x00040000
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_TBUNM1_RD_NO_PENDING_TRANS_SHIFT                       19
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_TBUNM1_RD_NO_PENDING_TRANS_MASK                        0x00080000
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_TBUNM0_WR_NO_PENDING_TRANS_SHIFT                       20
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_TBUNM0_WR_NO_PENDING_TRANS_MASK                        0x00100000
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_TBUNM0_RD_NO_PENDING_TRANS_SHIFT                       21
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_TBUNM0_RD_NO_PENDING_TRANS_MASK                        0x00200000
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_TBULL_WR_NO_PENDING_TRANS_SHIFT                        22
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_TBULL_WR_NO_PENDING_TRANS_MASK                         0x00400000
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_TBULL_RD_NO_PENDING_TRANS_SHIFT                        23
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_TBULL_RD_NO_PENDING_TRANS_MASK                         0x00800000
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_M2SUB_M2NOC_WR_NO_PENDING_TRANS_SHIFT                  24
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_M2SUB_M2NOC_WR_NO_PENDING_TRANS_MASK                   0x01000000
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_M2SUB_M2NOC_RD_NO_PENDING_TRANS_SHIFT                  25
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_M2SUB_M2NOC_RD_NO_PENDING_TRANS_MASK                   0x02000000
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_ISPSS_M2NOC_WR_NO_PENDING_TRANS_SHIFT                  26
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_ISPSS_M2NOC_WR_NO_PENDING_TRANS_MASK                   0x04000000
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_ISPSS_M2NOC_RD_NO_PENDING_TRANS_SHIFT                  27
#define PCTRL_MEDIA2_NOC_NO_PENDING_TRANS_PCTRL_INI_ISPSS_M2NOC_RD_NO_PENDING_TRANS_MASK                   0x08000000
#define PCTRL_DPU_NOC_TGT_TIMEOUT_PCTRL                    0x14a8
#define PCTRL_DPU_NOC_TGT_TIMEOUT_PCTRL_TMO_DPUNOC_DPUNUB_RT1_AXI4_256_W_SHIFT                             0
#define PCTRL_DPU_NOC_TGT_TIMEOUT_PCTRL_TMO_DPUNOC_DPUNUB_RT1_AXI4_256_W_MASK                              0x00000001
#define PCTRL_DPU_NOC_TGT_TIMEOUT_PCTRL_TMO_DPUNOC_DPUNUB_RT1_AXI4_256_R_SHIFT                             1
#define PCTRL_DPU_NOC_TGT_TIMEOUT_PCTRL_TMO_DPUNOC_DPUNUB_RT1_AXI4_256_R_MASK                              0x00000002
#define PCTRL_DPU_NOC_TGT_TIMEOUT_PCTRL_TMO_DPUNOC_DPUNUB_RT0_AXI4_256_W_SHIFT                             2
#define PCTRL_DPU_NOC_TGT_TIMEOUT_PCTRL_TMO_DPUNOC_DPUNUB_RT0_AXI4_256_W_MASK                              0x00000004
#define PCTRL_DPU_NOC_TGT_TIMEOUT_PCTRL_TMO_DPUNOC_DPUNUB_RT0_AXI4_256_R_SHIFT                             3
#define PCTRL_DPU_NOC_TGT_TIMEOUT_PCTRL_TMO_DPUNOC_DPUNUB_RT0_AXI4_256_R_MASK                              0x00000008
#define PCTRL_DPU_NOC_TGT_TIMEOUT_PCTRL_TMO_DPUNOC_DPUNUB_NRT1_AXI4_256_W_SHIFT                            4
#define PCTRL_DPU_NOC_TGT_TIMEOUT_PCTRL_TMO_DPUNOC_DPUNUB_NRT1_AXI4_256_W_MASK                             0x00000010
#define PCTRL_DPU_NOC_TGT_TIMEOUT_PCTRL_TMO_DPUNOC_DPUNUB_NRT1_AXI4_256_R_SHIFT                            5
#define PCTRL_DPU_NOC_TGT_TIMEOUT_PCTRL_TMO_DPUNOC_DPUNUB_NRT1_AXI4_256_R_MASK                             0x00000020
#define PCTRL_DPU_NOC_TGT_TIMEOUT_PCTRL_TMO_DPUNOC_DPUNUB_NRT0_AXI4_256_W_SHIFT                            6
#define PCTRL_DPU_NOC_TGT_TIMEOUT_PCTRL_TMO_DPUNOC_DPUNUB_NRT0_AXI4_256_W_MASK                             0x00000040
#define PCTRL_DPU_NOC_TGT_TIMEOUT_PCTRL_TMO_DPUNOC_DPUNUB_NRT0_AXI4_256_R_SHIFT                            7
#define PCTRL_DPU_NOC_TGT_TIMEOUT_PCTRL_TMO_DPUNOC_DPUNUB_NRT0_AXI4_256_R_MASK                             0x00000080
#define PCTRL_DPU_NOC_TGT_TIMEOUT_PCTRL_TMO_DPU_NOC_SERVICE_SHIFT                                          8
#define PCTRL_DPU_NOC_TGT_TIMEOUT_PCTRL_TMO_DPU_NOC_SERVICE_MASK                                           0x00000100
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL               0x14ac
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NUB_RT1_WR_NO_PENDING_TRANS_SHIFT                         0
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NUB_RT1_WR_NO_PENDING_TRANS_MASK                          0x00000001
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NUB_RT1_RD_NO_PENDING_TRANS_SHIFT                         1
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NUB_RT1_RD_NO_PENDING_TRANS_MASK                          0x00000002
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NUB_RT0_WR_NO_PENDING_TRANS_SHIFT                         2
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NUB_RT0_WR_NO_PENDING_TRANS_MASK                          0x00000004
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NUB_RT0_RD_NO_PENDING_TRANS_SHIFT                         3
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NUB_RT0_RD_NO_PENDING_TRANS_MASK                          0x00000008
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NUB_NRT1_WR_NO_PENDING_TRANS_SHIFT                        4
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NUB_NRT1_WR_NO_PENDING_TRANS_MASK                         0x00000010
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NUB_NRT1_RD_NO_PENDING_TRANS_SHIFT                        5
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NUB_NRT1_RD_NO_PENDING_TRANS_MASK                         0x00000020
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NUB_NRT0_WR_NO_PENDING_TRANS_SHIFT                        6
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NUB_NRT0_WR_NO_PENDING_TRANS_MASK                         0x00000040
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NUB_NRT0_RD_NO_PENDING_TRANS_SHIFT                        7
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NUB_NRT0_RD_NO_PENDING_TRANS_MASK                         0x00000080
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_DPU_NOC_SERVICE_WR_NO_PENDING_TRANS_SHIFT                 8
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_DPU_NOC_SERVICE_WR_NO_PENDING_TRANS_MASK                  0x00000100
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_DPU_NOC_SERVICE_RD_NO_PENDING_TRANS_SHIFT                 9
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_DPU_NOC_SERVICE_RD_NO_PENDING_TRANS_MASK                  0x00000200
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_INI_DPU_TCUBIST_WR_NO_PENDING_TRANS_SHIFT                     10
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_INI_DPU_TCUBIST_WR_NO_PENDING_TRANS_MASK                      0x00000400
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_INI_DPU_TCUBIST_RD_NO_PENDING_TRANS_SHIFT                     11
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_INI_DPU_TCUBIST_RD_NO_PENDING_TRANS_MASK                      0x00000800
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_INI_P6_RT_RD_NO_PENDING_TRANS_SHIFT                           12
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_INI_P6_RT_RD_NO_PENDING_TRANS_MASK                            0x00001000
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_INI_P5_RT_WR_NO_PENDING_TRANS_SHIFT                           13
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_INI_P5_RT_WR_NO_PENDING_TRANS_MASK                            0x00002000
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_INI_P5_RT_RD_NO_PENDING_TRANS_SHIFT                           14
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_INI_P5_RT_RD_NO_PENDING_TRANS_MASK                            0x00004000
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_INI_P4_NRT_WR_NO_PENDING_TRANS_SHIFT                          15
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_INI_P4_NRT_WR_NO_PENDING_TRANS_MASK                           0x00008000
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_INI_P4_NRT_RD_NO_PENDING_TRANS_SHIFT                          16
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_INI_P4_NRT_RD_NO_PENDING_TRANS_MASK                           0x00010000
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_INI_P3_NRT_RD_NO_PENDING_TRANS_SHIFT                          17
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_INI_P3_NRT_RD_NO_PENDING_TRANS_MASK                           0x00020000
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_INI_P2_RT_RD_NO_PENDING_TRANS_SHIFT                           18
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_INI_P2_RT_RD_NO_PENDING_TRANS_MASK                            0x00040000
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_INI_P1_RT_RD_NO_PENDING_TRANS_SHIFT                           19
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_INI_P1_RT_RD_NO_PENDING_TRANS_MASK                            0x00080000
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_INI_P0_RT_RD_NO_PENDING_TRANS_SHIFT                           20
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_INI_P0_RT_RD_NO_PENDING_TRANS_MASK                            0x00100000
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_INI_DPU_DCDR_WR_NO_PENDING_TRANS_SHIFT                        21
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_INI_DPU_DCDR_WR_NO_PENDING_TRANS_MASK                         0x00200000
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_INI_DPU_DCDR_RD_NO_PENDING_TRANS_SHIFT                        22
#define PCTRL_DPU_NOC_NO_PENDING_TRANS_PCTRL_INI_DPU_DCDR_RD_NO_PENDING_TRANS_MASK                         0x00400000
#define PCTRL_MEDIA1_NOC_TGT_TIMEOUT_PCTRL                 0x14b0
#define PCTRL_MEDIA1_NOC_TGT_TIMEOUT_PCTRL_TMO_MEDIA1_NOC_SERVICE_SHIFT                                    0
#define PCTRL_MEDIA1_NOC_TGT_TIMEOUT_PCTRL_TMO_MEDIA1_NOC_SERVICE_MASK                                     0x00000001
#define PCTRL_MEDIA1_NOC_TGT_TIMEOUT_PCTRL_TMO_M1NOC_M1NUB_RT_AXI4_256_W_SHIFT                             1
#define PCTRL_MEDIA1_NOC_TGT_TIMEOUT_PCTRL_TMO_M1NOC_M1NUB_RT_AXI4_256_W_MASK                              0x00000002
#define PCTRL_MEDIA1_NOC_TGT_TIMEOUT_PCTRL_TMO_M1NOC_M1NUB_RT_AXI4_256_R_SHIFT                             2
#define PCTRL_MEDIA1_NOC_TGT_TIMEOUT_PCTRL_TMO_M1NOC_M1NUB_RT_AXI4_256_R_MASK                              0x00000004
#define PCTRL_MEDIA1_NOC_TGT_TIMEOUT_PCTRL_TMO_M1NOC_M1NUB_NRT_AXI4_256_W_SHIFT                            3
#define PCTRL_MEDIA1_NOC_TGT_TIMEOUT_PCTRL_TMO_M1NOC_M1NUB_NRT_AXI4_256_W_MASK                             0x00000008
#define PCTRL_MEDIA1_NOC_TGT_TIMEOUT_PCTRL_TMO_M1NOC_M1NUB_NRT_AXI4_256_R_SHIFT                            4
#define PCTRL_MEDIA1_NOC_TGT_TIMEOUT_PCTRL_TMO_M1NOC_M1NUB_NRT_AXI4_256_R_MASK                             0x00000010
#define PCTRL_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL            0x14b4
#define PCTRL_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_TGT_NUB_RT_WR_NO_PENDING_TRANS_SHIFT                       0
#define PCTRL_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_TGT_NUB_RT_WR_NO_PENDING_TRANS_MASK                        0x00000001
#define PCTRL_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_TGT_NUB_RT_RD_NO_PENDING_TRANS_SHIFT                       1
#define PCTRL_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_TGT_NUB_RT_RD_NO_PENDING_TRANS_MASK                        0x00000002
#define PCTRL_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_TGT_NUB_NRT_WR_NO_PENDING_TRANS_SHIFT                      2
#define PCTRL_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_TGT_NUB_NRT_WR_NO_PENDING_TRANS_MASK                       0x00000004
#define PCTRL_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_TGT_NUB_NRT_RD_NO_PENDING_TRANS_SHIFT                      3
#define PCTRL_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_TGT_NUB_NRT_RD_NO_PENDING_TRANS_MASK                       0x00000008
#define PCTRL_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_TGT_MEDIA1_NOC_SERVICE_WR_NO_PENDING_TRANS_SHIFT           4
#define PCTRL_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_TGT_MEDIA1_NOC_SERVICE_WR_NO_PENDING_TRANS_MASK            0x00000010
#define PCTRL_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_TGT_MEDIA1_NOC_SERVICE_RD_NO_PENDING_TRANS_SHIFT           5
#define PCTRL_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_TGT_MEDIA1_NOC_SERVICE_RD_NO_PENDING_TRANS_MASK            0x00000020
#define PCTRL_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_INI_M1_NOC_VEU_WR_NO_PENDING_TRANS_SHIFT                   6
#define PCTRL_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_INI_M1_NOC_VEU_WR_NO_PENDING_TRANS_MASK                    0x00000040
#define PCTRL_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_INI_M1_NOC_VEU_RD_NO_PENDING_TRANS_SHIFT                   7
#define PCTRL_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_INI_M1_NOC_VEU_RD_NO_PENDING_TRANS_MASK                    0x00000080
#define PCTRL_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_INI_M1_NOC_VDEC_WR_NO_PENDING_TRANS_SHIFT                  8
#define PCTRL_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_INI_M1_NOC_VDEC_WR_NO_PENDING_TRANS_MASK                   0x00000100
#define PCTRL_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_INI_M1_NOC_VDEC_RD_NO_PENDING_TRANS_SHIFT                  9
#define PCTRL_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_INI_M1_NOC_VDEC_RD_NO_PENDING_TRANS_MASK                   0x00000200
#define PCTRL_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_INI_M1_NOC_TCUBIST_WR_NO_PENDING_TRANS_SHIFT               10
#define PCTRL_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_INI_M1_NOC_TCUBIST_WR_NO_PENDING_TRANS_MASK                0x00000400
#define PCTRL_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_INI_M1_NOC_TCUBIST_RD_NO_PENDING_TRANS_SHIFT               11
#define PCTRL_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_INI_M1_NOC_TCUBIST_RD_NO_PENDING_TRANS_MASK                0x00000800
#define PCTRL_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_INI_M1_NOC_DCDR_WR_NO_PENDING_TRANS_SHIFT                  12
#define PCTRL_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_INI_M1_NOC_DCDR_WR_NO_PENDING_TRANS_MASK                   0x00001000
#define PCTRL_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_INI_M1_NOC_DCDR_RD_NO_PENDING_TRANS_SHIFT                  13
#define PCTRL_MEDIA1_NOC_NO_PENDING_TRANS_PCTRL_INI_M1_NOC_DCDR_RD_NO_PENDING_TRANS_MASK                   0x00002000
#define PCTRL_NPU_NOC_TGT_TIMEOUT_PCTRL                    0x14b8
#define PCTRL_NPU_NOC_TGT_TIMEOUT_PCTRL_TMO_NPU_VDSPTCM_DATA_AXI4_64_SHIFT                                 0
#define PCTRL_NPU_NOC_TGT_TIMEOUT_PCTRL_TMO_NPU_VDSPTCM_DATA_AXI4_64_MASK                                  0x00000001
#define PCTRL_NPU_NOC_TGT_TIMEOUT_PCTRL_TMO_NPU_REGCFG_APB4_32_SHIFT                                       1
#define PCTRL_NPU_NOC_TGT_TIMEOUT_PCTRL_TMO_NPU_REGCFG_APB4_32_MASK                                        0x00000002
#define PCTRL_NPU_NOC_TGT_TIMEOUT_PCTRL_TMO_NPU_PERI_APB4_32_SHIFT                                         2
#define PCTRL_NPU_NOC_TGT_TIMEOUT_PCTRL_TMO_NPU_PERI_APB4_32_MASK                                          0x00000004
#define PCTRL_NPU_NOC_TGT_TIMEOUT_PCTRL_TMO_NPU_NOC_SERVICE_SHIFT                                          3
#define PCTRL_NPU_NOC_TGT_TIMEOUT_PCTRL_TMO_NPU_NOC_SERVICE_MASK                                           0x00000008
#define PCTRL_NPU_NOC_TGT_TIMEOUT_PCTRL_TMO_NPU_MCUTCM_DATA_AHB5_64_SHIFT                                  4
#define PCTRL_NPU_NOC_TGT_TIMEOUT_PCTRL_TMO_NPU_MCUTCM_DATA_AHB5_64_MASK                                   0x00000010
#define PCTRL_NPU_NOC_TGT_TIMEOUT_PCTRL_TMO_NPU_NOC_RESERVE0_SHIFT                                         5
#define PCTRL_NPU_NOC_TGT_TIMEOUT_PCTRL_TMO_NPU_NOC_RESERVE0_MASK                                          0x00000020
#define PCTRL_NPU_NOC_TGT_TIMEOUT_PCTRL_TMO_NPU_CORECFG_APB4_32_SHIFT                                      6
#define PCTRL_NPU_NOC_TGT_TIMEOUT_PCTRL_TMO_NPU_CORECFG_APB4_32_MASK                                       0x00000040
#define PCTRL_NPU_NOC_TGT_TIMEOUT_PCTRL_TMO_NPU_AP_CFG_AXI4_32_SHIFT                                       7
#define PCTRL_NPU_NOC_TGT_TIMEOUT_PCTRL_TMO_NPU_AP_CFG_AXI4_32_MASK                                        0x00000080
#define PCTRL_NPU_NOC_TGT_TIMEOUT_PCTRL_TMO_NOC2CUB_RT_DATA_AXI4_256_W_SHIFT                               8
#define PCTRL_NPU_NOC_TGT_TIMEOUT_PCTRL_TMO_NOC2CUB_RT_DATA_AXI4_256_W_MASK                                0x00000100
#define PCTRL_NPU_NOC_TGT_TIMEOUT_PCTRL_TMO_NOC2CUB_RT_DATA_AXI4_256_R_SHIFT                               9
#define PCTRL_NPU_NOC_TGT_TIMEOUT_PCTRL_TMO_NOC2CUB_RT_DATA_AXI4_256_R_MASK                                0x00000200
#define PCTRL_NPU_NOC_TGT_TIMEOUT_PCTRL_TMO_NOC2CUB_NRT_DATA_AXI4_256_W_SHIFT                              10
#define PCTRL_NPU_NOC_TGT_TIMEOUT_PCTRL_TMO_NOC2CUB_NRT_DATA_AXI4_256_W_MASK                               0x00000400
#define PCTRL_NPU_NOC_TGT_TIMEOUT_PCTRL_TMO_NOC2CUB_NRT_DATA_AXI4_256_R_SHIFT                              11
#define PCTRL_NPU_NOC_TGT_TIMEOUT_PCTRL_TMO_NOC2CUB_NRT_DATA_AXI4_256_R_MASK                               0x00000800
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL               0x14bc
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NPU_VDSPTCM_NO_PENDING_TRANS_SHIFT                        0
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NPU_VDSPTCM_NO_PENDING_TRANS_MASK                         0x00000001
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NPU_REGCFG_NO_PENDING_TRANS_SHIFT                         1
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NPU_REGCFG_NO_PENDING_TRANS_MASK                          0x00000002
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NPU_PERI_NO_PENDING_TRANS_SHIFT                           2
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NPU_PERI_NO_PENDING_TRANS_MASK                            0x00000004
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NPU_NOC_SERVICE_WR_NO_PENDING_TRANS_SHIFT                 3
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NPU_NOC_SERVICE_WR_NO_PENDING_TRANS_MASK                  0x00000008
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NPU_NOC_SERVICE_RD_NO_PENDING_TRANS_SHIFT                 4
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NPU_NOC_SERVICE_RD_NO_PENDING_TRANS_MASK                  0x00000010
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NPU_MCUTCM_NO_PENDING_TRANS_SHIFT                         5
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NPU_MCUTCM_NO_PENDING_TRANS_MASK                          0x00000020
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NPU_NOC_NO_PENDING_TRANS_RESERVE0_SHIFT                   6
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NPU_NOC_NO_PENDING_TRANS_RESERVE0_MASK                    0x00000040
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NPU_CORECFG_NO_PENDING_TRANS_SHIFT                        7
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NPU_CORECFG_NO_PENDING_TRANS_MASK                         0x00000080
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NPU_AP_CFG_NO_PENDING_TRANS_SHIFT                         8
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NPU_AP_CFG_NO_PENDING_TRANS_MASK                          0x00000100
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NOC2CUB_RT_WR_NO_PENDING_TRANS_SHIFT                      9
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NOC2CUB_RT_WR_NO_PENDING_TRANS_MASK                       0x00000200
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NOC2CUB_RT_RD_NO_PENDING_TRANS_SHIFT                      10
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NOC2CUB_RT_RD_NO_PENDING_TRANS_MASK                       0x00000400
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NOC2CUB_NRT_WR_NO_PENDING_TRANS_SHIFT                     11
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NOC2CUB_NRT_WR_NO_PENDING_TRANS_MASK                      0x00000800
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NOC2CUB_NRT_RD_NO_PENDING_TRANS_SHIFT                     12
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_TGT_NOC2CUB_NRT_RD_NO_PENDING_TRANS_MASK                      0x00001000
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_VDSPSBI_NPU_WR_NO_PENDING_TRANS_SHIFT                     13
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_VDSPSBI_NPU_WR_NO_PENDING_TRANS_MASK                      0x00002000
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_VDSPSBI_NPU_RD_NO_PENDING_TRANS_SHIFT                     14
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_VDSPSBI_NPU_RD_NO_PENDING_TRANS_MASK                      0x00004000
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_VDSPID_NPU_WR_NO_PENDING_TRANS_SHIFT                      15
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_VDSPID_NPU_WR_NO_PENDING_TRANS_MASK                       0x00008000
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_VDSPID_NPU_RD_NO_PENDING_TRANS_SHIFT                      16
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_VDSPID_NPU_RD_NO_PENDING_TRANS_MASK                       0x00010000
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_TCU_NPU_WR_NO_PENDING_TRANS_SHIFT                         17
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_TCU_NPU_WR_NO_PENDING_TRANS_MASK                          0x00020000
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_TCU_NPU_RD_NO_PENDING_TRANS_SHIFT                         18
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_TCU_NPU_RD_NO_PENDING_TRANS_MASK                          0x00040000
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_MCU_NPU_WR_NO_PENDING_TRANS_SHIFT                         19
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_MCU_NPU_WR_NO_PENDING_TRANS_MASK                          0x00080000
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_MCU_NPU_RD_NO_PENDING_TRANS_SHIFT                         20
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_MCU_NPU_RD_NO_PENDING_TRANS_MASK                          0x00100000
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_MCU_NPU_CFG_WR_NO_PENDING_TRANS_SHIFT                     21
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_MCU_NPU_CFG_WR_NO_PENDING_TRANS_MASK                      0x00200000
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_MCU_NPU_CFG_RD_NO_PENDING_TRANS_SHIFT                     22
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_MCU_NPU_CFG_RD_NO_PENDING_TRANS_MASK                      0x00400000
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_CP_NPU_WR_NO_PENDING_TRANS_SHIFT                          23
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_CP_NPU_WR_NO_PENDING_TRANS_MASK                           0x00800000
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_CP_NPU_RD_NO_PENDING_TRANS_SHIFT                          24
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_CP_NPU_RD_NO_PENDING_TRANS_MASK                           0x01000000
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_AP_NPU_CFG_WR_NO_PENDING_TRANS_SHIFT                      25
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_AP_NPU_CFG_WR_NO_PENDING_TRANS_MASK                       0x02000000
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_AP_NPU_CFG_RD_NO_PENDING_TRANS_SHIFT                      26
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_AP_NPU_CFG_RD_NO_PENDING_TRANS_MASK                       0x04000000
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_BELLTCU_NPU_WR_NO_PENDING_TRANS_SHIFT                     27
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_BELLTCU_NPU_WR_NO_PENDING_TRANS_MASK                      0x08000000
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_BELLTCU_NPU_RD_NO_PENDING_TRANS_SHIFT                     28
#define PCTRL_NPU_NOC_NO_PENDING_TRANS_PCTRL_INI_BELLTCU_NPU_RD_NO_PENDING_TRANS_MASK                      0x10000000
#define PCTRL_NPU_CFG_NOC_TGT_TIMEOUT_PCTRL                0x14c0
#define PCTRL_NPU_CFG_NOC_TGT_TIMEOUT_PCTRL_TMO_NPUCFG_SYSCFG_AXI4_32_SHIFT                                0
#define PCTRL_NPU_CFG_NOC_TGT_TIMEOUT_PCTRL_TMO_NPUCFG_SYSCFG_AXI4_32_MASK                                 0x00000001
#define PCTRL_NPU_CFG_NOC_TGT_TIMEOUT_PCTRL_TMO_NPUCFG_DCDR_APB4_32_SHIFT                                  1
#define PCTRL_NPU_CFG_NOC_TGT_TIMEOUT_PCTRL_TMO_NPUCFG_DCDR_APB4_32_MASK                                   0x00000002
#define PCTRL_NPU_CFG_NOC_TGT_TIMEOUT_PCTRL_TMO_NPU_CFG_NOC_SERVICE_SHIFT                                  2
#define PCTRL_NPU_CFG_NOC_TGT_TIMEOUT_PCTRL_TMO_NPU_CFG_NOC_SERVICE_MASK                                   0x00000004
#define PCTRL_NPU_CFG_NOC_TGT_TIMEOUT_PCTRL_TMO_AP_NPU_CFG_AXI4_32_SHIFT                                   3
#define PCTRL_NPU_CFG_NOC_TGT_TIMEOUT_PCTRL_TMO_AP_NPU_CFG_AXI4_32_MASK                                    0x00000008
#define PCTRL_NPU_CFG_NOC_NO_PENDING_TRANS_PCTRL           0x14c4
#define PCTRL_NPU_CFG_NOC_NO_PENDING_TRANS_PCTRL_TGT_NPUCFG_SYSCFG_NO_PENDING_TRANS_SHIFT                  0
#define PCTRL_NPU_CFG_NOC_NO_PENDING_TRANS_PCTRL_TGT_NPUCFG_SYSCFG_NO_PENDING_TRANS_MASK                   0x00000001
#define PCTRL_NPU_CFG_NOC_NO_PENDING_TRANS_PCTRL_TGT_NPUCFG_DCDR_NO_PENDING_TRANS_SHIFT                    1
#define PCTRL_NPU_CFG_NOC_NO_PENDING_TRANS_PCTRL_TGT_NPUCFG_DCDR_NO_PENDING_TRANS_MASK                     0x00000002
#define PCTRL_NPU_CFG_NOC_NO_PENDING_TRANS_PCTRL_TGT_NPU_CFG_NOC_SERVICE_WR_NO_PENDING_TRANS_SHIFT         2
#define PCTRL_NPU_CFG_NOC_NO_PENDING_TRANS_PCTRL_TGT_NPU_CFG_NOC_SERVICE_WR_NO_PENDING_TRANS_MASK          0x00000004
#define PCTRL_NPU_CFG_NOC_NO_PENDING_TRANS_PCTRL_TGT_NPU_CFG_NOC_SERVICE_RD_NO_PENDING_TRANS_SHIFT         3
#define PCTRL_NPU_CFG_NOC_NO_PENDING_TRANS_PCTRL_TGT_NPU_CFG_NOC_SERVICE_RD_NO_PENDING_TRANS_MASK          0x00000008
#define PCTRL_NPU_CFG_NOC_NO_PENDING_TRANS_PCTRL_TGT_AP_NPU_CFG_NO_PENDING_TRANS_SHIFT                     4
#define PCTRL_NPU_CFG_NOC_NO_PENDING_TRANS_PCTRL_TGT_AP_NPU_CFG_NO_PENDING_TRANS_MASK                      0x00000010
#define PCTRL_NPU_CFG_NOC_NO_PENDING_TRANS_PCTRL_INI_SYSCFG_NPUCFG_WR_NO_PENDING_TRANS_SHIFT               5
#define PCTRL_NPU_CFG_NOC_NO_PENDING_TRANS_PCTRL_INI_SYSCFG_NPUCFG_WR_NO_PENDING_TRANS_MASK                0x00000020
#define PCTRL_NPU_CFG_NOC_NO_PENDING_TRANS_PCTRL_INI_SYSCFG_NPUCFG_RD_NO_PENDING_TRANS_SHIFT               6
#define PCTRL_NPU_CFG_NOC_NO_PENDING_TRANS_PCTRL_INI_SYSCFG_NPUCFG_RD_NO_PENDING_TRANS_MASK                0x00000040
#define PCTRL_NPU_CFG_NOC_NO_PENDING_TRANS_PCTRL_INI_NPU_AP_CFG_WR_NO_PENDING_TRANS_SHIFT                  7
#define PCTRL_NPU_CFG_NOC_NO_PENDING_TRANS_PCTRL_INI_NPU_AP_CFG_WR_NO_PENDING_TRANS_MASK                   0x00000080
#define PCTRL_NPU_CFG_NOC_NO_PENDING_TRANS_PCTRL_INI_NPU_AP_CFG_RD_NO_PENDING_TRANS_SHIFT                  8
#define PCTRL_NPU_CFG_NOC_NO_PENDING_TRANS_PCTRL_INI_NPU_AP_CFG_RD_NO_PENDING_TRANS_MASK                   0x00000100
#define PCTRL_HSS2_MEM_LGROUP0                             0x1800
#define PCTRL_HSS2_MEM_LGROUP0_SC_PCIE0_MEM_SD_SHIFT                                                       0
#define PCTRL_HSS2_MEM_LGROUP0_SC_PCIE0_MEM_SD_MASK                                                        0x00000001
#define PCTRL_HSS2_MEM_LGROUP0_SC_PCIE1_MEM_SD_SHIFT                                                       1
#define PCTRL_HSS2_MEM_LGROUP0_SC_PCIE1_MEM_SD_MASK                                                        0x00000002
#define PCTRL_HSS2_MEM_LGROUP0_SC_PCIE2_MEM_SD_SHIFT                                                       2
#define PCTRL_HSS2_MEM_LGROUP0_SC_PCIE2_MEM_SD_MASK                                                        0x00000004
#define PCTRL_HSS2_MEM_LGROUP0_SC_PCIE3_MEM_SD_SHIFT                                                       3
#define PCTRL_HSS2_MEM_LGROUP0_SC_PCIE3_MEM_SD_MASK                                                        0x00000008
#define PCTRL_HSS2_MEM_LGROUP0_SC_PCIE4_MEM_SD_SHIFT                                                       4
#define PCTRL_HSS2_MEM_LGROUP0_SC_PCIE4_MEM_SD_MASK                                                        0x00000010
#define PCTRL_HSS2_MEM_LGROUP0_SC_XGMAC_MEM_SD_SHIFT                                                       5
#define PCTRL_HSS2_MEM_LGROUP0_SC_XGMAC_MEM_SD_MASK                                                        0x00000020
#define PCTRL_HSS2_MEM_LGROUP0_SC_PCIE0_MEM_DS_SHIFT                                                       6
#define PCTRL_HSS2_MEM_LGROUP0_SC_PCIE0_MEM_DS_MASK                                                        0x00000040
#define PCTRL_HSS2_MEM_LGROUP0_SC_PCIE1_MEM_DS_SHIFT                                                       7
#define PCTRL_HSS2_MEM_LGROUP0_SC_PCIE1_MEM_DS_MASK                                                        0x00000080
#define PCTRL_HSS2_MEM_LGROUP0_SC_PCIE2_MEM_DS_SHIFT                                                       8
#define PCTRL_HSS2_MEM_LGROUP0_SC_PCIE2_MEM_DS_MASK                                                        0x00000100
#define PCTRL_HSS2_MEM_LGROUP0_SC_PCIE3_MEM_DS_SHIFT                                                       9
#define PCTRL_HSS2_MEM_LGROUP0_SC_PCIE3_MEM_DS_MASK                                                        0x00000200
#define PCTRL_HSS2_MEM_LGROUP0_SC_PCIE4_MEM_DS_SHIFT                                                       10
#define PCTRL_HSS2_MEM_LGROUP0_SC_PCIE4_MEM_DS_MASK                                                        0x00000400
#define PCTRL_HSS2_MEM_LGROUP0_SC_XGMAC_MEM_DS_SHIFT                                                       11
#define PCTRL_HSS2_MEM_LGROUP0_SC_XGMAC_MEM_DS_MASK                                                        0x00000800
#define PCTRL_HSS2_MEM_LGROUP1                             0x1804
#define PCTRL_HSS2_MEM_LGROUP1_SC_SDIO_MEM_SD_SHIFT                                                        0
#define PCTRL_HSS2_MEM_LGROUP1_SC_SDIO_MEM_SD_MASK                                                         0x00000001
#define PCTRL_HSS2_MEM_LGROUP1_SC_SDIO_MEM_DS_SHIFT                                                        1
#define PCTRL_HSS2_MEM_LGROUP1_SC_SDIO_MEM_DS_MASK                                                         0x00000002
#define PCTRL_HSS2_MEM_LGROUP1_SC_HSS2_TCU_MEM_SD_SHIFT                                                    2
#define PCTRL_HSS2_MEM_LGROUP1_SC_HSS2_TCU_MEM_SD_MASK                                                     0x00000004
#define PCTRL_HSS2_MEM_LGROUP1_SC_HSS2_TCU_MEM_DS_SHIFT                                                    3
#define PCTRL_HSS2_MEM_LGROUP1_SC_HSS2_TCU_MEM_DS_MASK                                                     0x00000008
#define PCTRL_HSS2_MEM_LPSTATUS0                           0x1808
#define PCTRL_HSS2_MEM_LPSTATUS0_PCIE0_MEM_SD_ACK_SHIFT                                                    0
#define PCTRL_HSS2_MEM_LPSTATUS0_PCIE0_MEM_SD_ACK_MASK                                                     0x00000001
#define PCTRL_HSS2_MEM_LPSTATUS0_PCIE1_MEM_SD_ACK_SHIFT                                                    1
#define PCTRL_HSS2_MEM_LPSTATUS0_PCIE1_MEM_SD_ACK_MASK                                                     0x00000002
#define PCTRL_HSS2_MEM_LPSTATUS0_PCIE2_MEM_SD_ACK_SHIFT                                                    2
#define PCTRL_HSS2_MEM_LPSTATUS0_PCIE2_MEM_SD_ACK_MASK                                                     0x00000004
#define PCTRL_HSS2_MEM_LPSTATUS0_PCIE3_MEM_SD_ACK_SHIFT                                                    3
#define PCTRL_HSS2_MEM_LPSTATUS0_PCIE3_MEM_SD_ACK_MASK                                                     0x00000008
#define PCTRL_HSS2_MEM_LPSTATUS0_PCIE4_MEM_SD_ACK_SHIFT                                                    4
#define PCTRL_HSS2_MEM_LPSTATUS0_PCIE4_MEM_SD_ACK_MASK                                                     0x00000010
#define PCTRL_HSS2_MEM_LPSTATUS0_XGMAC_MEM_SD_ACK_SHIFT                                                    5
#define PCTRL_HSS2_MEM_LPSTATUS0_XGMAC_MEM_SD_ACK_MASK                                                     0x00000020
#define PCTRL_HSS2_MEM_LPSTATUS0_PCIE0_MEM_DS_ACK_SHIFT                                                    6
#define PCTRL_HSS2_MEM_LPSTATUS0_PCIE0_MEM_DS_ACK_MASK                                                     0x00000040
#define PCTRL_HSS2_MEM_LPSTATUS0_PCIE1_MEM_DS_ACK_SHIFT                                                    7
#define PCTRL_HSS2_MEM_LPSTATUS0_PCIE1_MEM_DS_ACK_MASK                                                     0x00000080
#define PCTRL_HSS2_MEM_LPSTATUS0_PCIE2_MEM_DS_ACK_SHIFT                                                    8
#define PCTRL_HSS2_MEM_LPSTATUS0_PCIE2_MEM_DS_ACK_MASK                                                     0x00000100
#define PCTRL_HSS2_MEM_LPSTATUS0_PCIE3_MEM_DS_ACK_SHIFT                                                    9
#define PCTRL_HSS2_MEM_LPSTATUS0_PCIE3_MEM_DS_ACK_MASK                                                     0x00000200
#define PCTRL_HSS2_MEM_LPSTATUS0_PCIE4_MEM_DS_ACK_SHIFT                                                    10
#define PCTRL_HSS2_MEM_LPSTATUS0_PCIE4_MEM_DS_ACK_MASK                                                     0x00000400
#define PCTRL_HSS2_MEM_LPSTATUS0_XGMAC_MEM_DS_ACK_SHIFT                                                    11
#define PCTRL_HSS2_MEM_LPSTATUS0_XGMAC_MEM_DS_ACK_MASK                                                     0x00000800
#define PCTRL_HSS2_MEM_LPSTATUS1                           0x180c
#define PCTRL_HSS2_MEM_LPSTATUS1_SDIO_MEM_SD_ACK_SHIFT                                                     0
#define PCTRL_HSS2_MEM_LPSTATUS1_SDIO_MEM_SD_ACK_MASK                                                      0x00000001
#define PCTRL_HSS2_MEM_LPSTATUS1_SDIO_MEM_DS_ACK_SHIFT                                                     1
#define PCTRL_HSS2_MEM_LPSTATUS1_SDIO_MEM_DS_ACK_MASK                                                      0x00000002
#define PCTRL_HSS2_MEM_LPSTATUS1_HSS2_TCU_MEM_DS_ACK_SHIFT                                                 2
#define PCTRL_HSS2_MEM_LPSTATUS1_HSS2_TCU_MEM_DS_ACK_MASK                                                  0x00000004
#define PCTRL_HSS2_MEM_LPSTATUS1_HSS2_TCU_MEM_SD_ACK_SHIFT                                                 3
#define PCTRL_HSS2_MEM_LPSTATUS1_HSS2_TCU_MEM_SD_ACK_MASK                                                  0x00000008
#define PCTRL_DSI_ISOLATION_GROUP0                         0x1810
#define PCTRL_DSI_ISOLATION_GROUP0_SC_DSI_ISO_EN_SHIFT                                                     0
#define PCTRL_DSI_ISOLATION_GROUP0_SC_DSI_ISO_EN_MASK                                                      0x00000001
#define PCTRL_DSI_MEM_LGROUP0                              0x1814
#define PCTRL_DSI_MEM_LGROUP0_SC_DSI0_MEM_SD_SHIFT                                                         0
#define PCTRL_DSI_MEM_LGROUP0_SC_DSI0_MEM_SD_MASK                                                          0x00000001
#define PCTRL_DSI_MEM_LGROUP0_SC_DSI1_MEM_SD_SHIFT                                                         1
#define PCTRL_DSI_MEM_LGROUP0_SC_DSI1_MEM_SD_MASK                                                          0x00000002
#define PCTRL_DSI_MEM_LGROUP0_SC_DSI0_MEM_DS_SHIFT                                                         2
#define PCTRL_DSI_MEM_LGROUP0_SC_DSI0_MEM_DS_MASK                                                          0x00000004
#define PCTRL_DSI_MEM_LGROUP0_SC_DSI1_MEM_DS_SHIFT                                                         3
#define PCTRL_DSI_MEM_LGROUP0_SC_DSI1_MEM_DS_MASK                                                          0x00000008
#define PCTRL_DSI_MEM_LPCSTATUS0                           0x1818
#define PCTRL_DSI_MEM_LPCSTATUS0_DSI0_MEM_SD_ACK_SHIFT                                                     0
#define PCTRL_DSI_MEM_LPCSTATUS0_DSI0_MEM_SD_ACK_MASK                                                      0x00000001
#define PCTRL_DSI_MEM_LPCSTATUS0_DSI1_MEM_SD_ACK_SHIFT                                                     1
#define PCTRL_DSI_MEM_LPCSTATUS0_DSI1_MEM_SD_ACK_MASK                                                      0x00000002
#define PCTRL_DSI_MEM_LPCSTATUS0_DSI0_MEM_DS_ACK_SHIFT                                                     2
#define PCTRL_DSI_MEM_LPCSTATUS0_DSI0_MEM_DS_ACK_MASK                                                      0x00000004
#define PCTRL_DSI_MEM_LPCSTATUS0_DSI1_MEM_DS_ACK_SHIFT                                                     3
#define PCTRL_DSI_MEM_LPCSTATUS0_DSI1_MEM_DS_ACK_MASK                                                      0x00000008
#define PCTRL_CSI_ISOLATION_GROUP0                         0x181c
#define PCTRL_CSI_ISOLATION_GROUP0_SC_CSI_ISO_EN_SHIFT                                                     0
#define PCTRL_CSI_ISOLATION_GROUP0_SC_CSI_ISO_EN_MASK                                                      0x00000001
#define PCTRL_CSI_MEM_LGROUP0                              0x1820
#define PCTRL_CSI_MEM_LGROUP0_SC_CSI_MEM_DS_SHIFT                                                          0
#define PCTRL_CSI_MEM_LGROUP0_SC_CSI_MEM_DS_MASK                                                           0x00000001
#define PCTRL_CSI_MEM_LGROUP0_SC_CSI_MEM_SD_SHIFT                                                          1
#define PCTRL_CSI_MEM_LGROUP0_SC_CSI_MEM_SD_MASK                                                           0x00000002
#define PCTRL_CSI_MEM_LPCSTATUS0                           0x1824
#define PCTRL_CSI_MEM_LPCSTATUS0_SC_CSI_MEM_DS_ACK_SHIFT                                                   0
#define PCTRL_CSI_MEM_LPCSTATUS0_SC_CSI_MEM_DS_ACK_MASK                                                    0x00000001
#define PCTRL_CSI_MEM_LPCSTATUS0_CSI_MEM_SD_ACK_SHIFT                                                      1
#define PCTRL_CSI_MEM_LPCSTATUS0_CSI_MEM_SD_ACK_MASK                                                       0x00000002
#define PCTRL_MEDIA1_ISOLATION_GROUP0                      0x1828
#define PCTRL_MEDIA1_ISOLATION_GROUP0_SC_MEDIA1_ISO_EN_SHIFT                                               0
#define PCTRL_MEDIA1_ISOLATION_GROUP0_SC_MEDIA1_ISO_EN_MASK                                                0x00000001
#define PCTRL_MEDIA2_ISOLATION_GROUP0                      0x182c
#define PCTRL_MEDIA2_ISOLATION_GROUP0_SC_MEDIA2_ISO_EN_SHIFT                                               0
#define PCTRL_MEDIA2_ISOLATION_GROUP0_SC_MEDIA2_ISO_EN_MASK                                                0x00000001
#define PCTRL_SATELLITE_POWER_GROUP0                       0x1830
#define PCTRL_SATELLITE_POWER_GROUP0_SC_SATELLITE_MTCMOS_EN_SHIFT                                          0
#define PCTRL_SATELLITE_POWER_GROUP0_SC_SATELLITE_MTCMOS_EN_MASK                                           0x00000001
#define PCTRL_SATELLITE_POWER_STATUS0                      0x1834
#define PCTRL_SATELLITE_POWER_STATUS0_SATELLITE_MTCMOS_ACK_SHIFT                                           0
#define PCTRL_SATELLITE_POWER_STATUS0_SATELLITE_MTCMOS_ACK_MASK                                            0x00000001
#define PCTRL_SATELLITE_ISOLATION_GROUP0                   0x1838
#define PCTRL_SATELLITE_ISOLATION_GROUP0_SC_SATELLITE_ISO_EN_SHIFT                                         0
#define PCTRL_SATELLITE_ISOLATION_GROUP0_SC_SATELLITE_ISO_EN_MASK                                          0x00000001
#define PCTRL_SATELLITE_MEM_LGROUP0                        0x183c
#define PCTRL_SATELLITE_MEM_LGROUP0_SC_SATELLITE_MEM_DS_SHIFT                                              0
#define PCTRL_SATELLITE_MEM_LGROUP0_SC_SATELLITE_MEM_DS_MASK                                               0x00000001
#define PCTRL_SATELLITE_MEM_LGROUP0_SC_SATELLITE_MEM_SD_SHIFT                                              1
#define PCTRL_SATELLITE_MEM_LGROUP0_SC_SATELLITE_MEM_SD_MASK                                               0x00000002
#define PCTRL_SATELLITE_MEM_LPSTATUS0                      0x1840
#define PCTRL_SATELLITE_MEM_LPSTATUS0_SATELLITE_MEM_DS_ACK_SHIFT                                           0
#define PCTRL_SATELLITE_MEM_LPSTATUS0_SATELLITE_MEM_DS_ACK_MASK                                            0x00000001
#define PCTRL_SATELLITE_MEM_LPSTATUS0_SATELLITE_MEM_SD_ACK_SHIFT                                           1
#define PCTRL_SATELLITE_MEM_LPSTATUS0_SATELLITE_MEM_SD_ACK_MASK                                            0x00000002
#define PCTRL_PARTID_SATCOM_CORE1_MST                      0x1844
#define PCTRL_PARTID_SATCOM_CORE1_MST_PARTID_SATCOM_CORE1_MST_SHIFT                                        0
#define PCTRL_PARTID_SATCOM_CORE1_MST_PARTID_SATCOM_CORE1_MST_MASK                                         0x0000001f
#define PCTRL_PARTID_SATCOM_CORE2_MST                      0x1848
#define PCTRL_PARTID_SATCOM_CORE2_MST_PARTID_SATCOM_CORE2_MST_SHIFT                                        0
#define PCTRL_PARTID_SATCOM_CORE2_MST_PARTID_SATCOM_CORE2_MST_MASK                                         0x0000001f
#define PCTRL_PARTID_SATCOM_DMA_MST                        0x184c
#define PCTRL_PARTID_SATCOM_DMA_MST_PARTID_SATCOM_DMA_MST_SHIFT                                            0
#define PCTRL_PARTID_SATCOM_DMA_MST_PARTID_SATCOM_DMA_MST_MASK                                             0x0000001f
#define PCTRL_PROCM_CLEAR                                  0x1850
#define PCTRL_PROCM_CLEAR_PROCM_CLEAR_SHIFT                                                                0
#define PCTRL_PROCM_CLEAR_PROCM_CLEAR_MASK                                                                 0x00000001
#define PCTRL_PROCM_RO_SEL                                 0x1854
#define PCTRL_PROCM_RO_SEL_PROCM_RO_SEL_SHIFT                                                              0
#define PCTRL_PROCM_RO_SEL_PROCM_RO_SEL_MASK                                                               0x0000007f
#define PCTRL_PROCM_TIMER_SEL                              0x1858
#define PCTRL_PROCM_TIMER_SEL_PROCM_TIMER_SEL_SHIFT                                                        0
#define PCTRL_PROCM_TIMER_SEL_PROCM_TIMER_SEL_MASK                                                         0x00000003
#define PCTRL_PROCM_RO_EN                                  0x185c
#define PCTRL_PROCM_RO_EN_PROCM_RO_EN_SHIFT                                                                0
#define PCTRL_PROCM_RO_EN_PROCM_RO_EN_MASK                                                                 0x00000001
#define PCTRL_PROCM_RO_CLK_DIV                             0x1860
#define PCTRL_PROCM_RO_CLK_DIV_PROCM_RO_CLK_DIV_SHIFT                                                      0
#define PCTRL_PROCM_RO_CLK_DIV_PROCM_RO_CLK_DIV_MASK                                                       0x00000001
#define PCTRL_PROCM_RO_DBG_DIV                             0x1864
#define PCTRL_PROCM_RO_DBG_DIV_PROCM_RO_DBG_DIV_SHIFT                                                      0
#define PCTRL_PROCM_RO_DBG_DIV_PROCM_RO_DBG_DIV_MASK                                                       0x0000003f
#define PCTRL_PROCM_CLK_GT                                 0x1868
#define PCTRL_PROCM_CLK_GT_PROCM_CLK_GT_SHIFT                                                              0
#define PCTRL_PROCM_CLK_GT_PROCM_CLK_GT_MASK                                                               0x00000001
#define PCTRL_PROCM_DOUT                                   0x186c
#define PCTRL_PROCM_DOUT_PROCM_DOUT_SHIFT                                                                  0
#define PCTRL_PROCM_DOUT_PROCM_DOUT_MASK                                                                   0x01ffffff
#define PCTRL_UHA_MEM_LGROUP0                              0x1870
#define PCTRL_UHA_MEM_LGROUP0_SC_UHA_DATA_SW_RET_MEM_WG0_SD_SHIFT                                          0
#define PCTRL_UHA_MEM_LGROUP0_SC_UHA_DATA_SW_RET_MEM_WG0_SD_MASK                                           0x00000001
#define PCTRL_UHA_MEM_LGROUP0_SC_UHA_DATA_SW_MEM_WG1_SD_SHIFT                                              1
#define PCTRL_UHA_MEM_LGROUP0_SC_UHA_DATA_SW_MEM_WG1_SD_MASK                                               0x00000002
#define PCTRL_UHA_MEM_LGROUP0_SC_UHA_DATA_SW_MEM_WG2_SD_SHIFT                                              2
#define PCTRL_UHA_MEM_LGROUP0_SC_UHA_DATA_SW_MEM_WG2_SD_MASK                                               0x00000004
#define PCTRL_UHA_MEM_LGROUP0_SC_UHA_DATA_SW_MEM_WG3_SD_SHIFT                                              3
#define PCTRL_UHA_MEM_LGROUP0_SC_UHA_DATA_SW_MEM_WG3_SD_MASK                                               0x00000008
#define PCTRL_UHA_MEM_LGROUP0_SC_UHA_DATA_SW_RET_MEM_WG0_DS_SHIFT                                          4
#define PCTRL_UHA_MEM_LGROUP0_SC_UHA_DATA_SW_RET_MEM_WG0_DS_MASK                                           0x00000010
#define PCTRL_UHA_MEM_LGROUP0_SC_UHA_DATA_SW_MEM_WG1_DS_SHIFT                                              5
#define PCTRL_UHA_MEM_LGROUP0_SC_UHA_DATA_SW_MEM_WG1_DS_MASK                                               0x00000020
#define PCTRL_UHA_MEM_LGROUP0_SC_UHA_DATA_SW_MEM_WG2_DS_SHIFT                                              6
#define PCTRL_UHA_MEM_LGROUP0_SC_UHA_DATA_SW_MEM_WG2_DS_MASK                                               0x00000040
#define PCTRL_UHA_MEM_LGROUP0_SC_UHA_DATA_SW_MEM_WG3_DS_SHIFT                                              7
#define PCTRL_UHA_MEM_LGROUP0_SC_UHA_DATA_SW_MEM_WG3_DS_MASK                                               0x00000080
#define PCTRL_UHA_MEM_LGROUP0_SC_UHA_TAG_SW_RET_MEM_SD_SHIFT                                               8
#define PCTRL_UHA_MEM_LGROUP0_SC_UHA_TAG_SW_RET_MEM_SD_MASK                                                0x00000100
#define PCTRL_UHA_MEM_LGROUP0_SC_UHA_TAG_SW_RET_MEM_DS_SHIFT                                               9
#define PCTRL_UHA_MEM_LGROUP0_SC_UHA_TAG_SW_RET_MEM_DS_MASK                                                0x00000200
#define PCTRL_UHA_MEM_LGROUP0_SC_UHA_DB_SW_MEM_SD_SHIFT                                                    10
#define PCTRL_UHA_MEM_LGROUP0_SC_UHA_DB_SW_MEM_SD_MASK                                                     0x00000400
#define PCTRL_UHA_MEM_LGROUP0_SC_UHA_DB_SW_MEM_DS_SHIFT                                                    11
#define PCTRL_UHA_MEM_LGROUP0_SC_UHA_DB_SW_MEM_DS_MASK                                                     0x00000800
#define PCTRL_UHA_MEM_LPSTATUS0                            0x1874
#define PCTRL_UHA_MEM_LPSTATUS0_UHA0_DATA_RET_MEM_WG0_SD_ACK_SHIFT                                         0
#define PCTRL_UHA_MEM_LPSTATUS0_UHA0_DATA_RET_MEM_WG0_SD_ACK_MASK                                          0x00000001
#define PCTRL_UHA_MEM_LPSTATUS0_UHA0_DATA_MEM_WG1_SD_ACK_SHIFT                                             1
#define PCTRL_UHA_MEM_LPSTATUS0_UHA0_DATA_MEM_WG1_SD_ACK_MASK                                              0x00000002
#define PCTRL_UHA_MEM_LPSTATUS0_UHA0_DATA_MEM_WG2_SD_ACK_SHIFT                                             2
#define PCTRL_UHA_MEM_LPSTATUS0_UHA0_DATA_MEM_WG2_SD_ACK_MASK                                              0x00000004
#define PCTRL_UHA_MEM_LPSTATUS0_UHA0_DATA_MEM_WG3_SD_ACK_SHIFT                                             3
#define PCTRL_UHA_MEM_LPSTATUS0_UHA0_DATA_MEM_WG3_SD_ACK_MASK                                              0x00000008
#define PCTRL_UHA_MEM_LPSTATUS0_UHA0_DATA_RET_MEM_WG0_DS_ACK_SHIFT                                         4
#define PCTRL_UHA_MEM_LPSTATUS0_UHA0_DATA_RET_MEM_WG0_DS_ACK_MASK                                          0x00000010
#define PCTRL_UHA_MEM_LPSTATUS0_UHA0_DATA_MEM_WG1_DS_ACK_SHIFT                                             5
#define PCTRL_UHA_MEM_LPSTATUS0_UHA0_DATA_MEM_WG1_DS_ACK_MASK                                              0x00000020
#define PCTRL_UHA_MEM_LPSTATUS0_UHA0_DATA_MEM_WG2_DS_ACK_SHIFT                                             6
#define PCTRL_UHA_MEM_LPSTATUS0_UHA0_DATA_MEM_WG2_DS_ACK_MASK                                              0x00000040
#define PCTRL_UHA_MEM_LPSTATUS0_UHA0_DATA_MEM_WG3_DS_ACK_SHIFT                                             7
#define PCTRL_UHA_MEM_LPSTATUS0_UHA0_DATA_MEM_WG3_DS_ACK_MASK                                              0x00000080
#define PCTRL_UHA_MEM_LPSTATUS0_UHA0_TAG_RET_MEM_SD_ACK_SHIFT                                              8
#define PCTRL_UHA_MEM_LPSTATUS0_UHA0_TAG_RET_MEM_SD_ACK_MASK                                               0x00000100
#define PCTRL_UHA_MEM_LPSTATUS0_UHA0_TAG_RET_MEM_DS_ACK_SHIFT                                              9
#define PCTRL_UHA_MEM_LPSTATUS0_UHA0_TAG_RET_MEM_DS_ACK_MASK                                               0x00000200
#define PCTRL_UHA_MEM_LPSTATUS0_UHA0_DB_MEM_SD_ACK_SHIFT                                                   10
#define PCTRL_UHA_MEM_LPSTATUS0_UHA0_DB_MEM_SD_ACK_MASK                                                    0x00000400
#define PCTRL_UHA_MEM_LPSTATUS0_UHA0_DB_MEM_DS_ACK_SHIFT                                                   11
#define PCTRL_UHA_MEM_LPSTATUS0_UHA0_DB_MEM_DS_ACK_MASK                                                    0x00000800
#define PCTRL_UHA_MEM_LPSTATUS1                            0x1878
#define PCTRL_UHA_MEM_LPSTATUS1_UHA1_DATA_RET_MEM_WG0_SD_ACK_SHIFT                                         0
#define PCTRL_UHA_MEM_LPSTATUS1_UHA1_DATA_RET_MEM_WG0_SD_ACK_MASK                                          0x00000001
#define PCTRL_UHA_MEM_LPSTATUS1_UHA1_DATA_MEM_WG1_SD_ACK_SHIFT                                             1
#define PCTRL_UHA_MEM_LPSTATUS1_UHA1_DATA_MEM_WG1_SD_ACK_MASK                                              0x00000002
#define PCTRL_UHA_MEM_LPSTATUS1_UHA1_DATA_MEM_WG2_SD_ACK_SHIFT                                             2
#define PCTRL_UHA_MEM_LPSTATUS1_UHA1_DATA_MEM_WG2_SD_ACK_MASK                                              0x00000004
#define PCTRL_UHA_MEM_LPSTATUS1_UHA1_DATA_MEM_WG3_SD_ACK_SHIFT                                             3
#define PCTRL_UHA_MEM_LPSTATUS1_UHA1_DATA_MEM_WG3_SD_ACK_MASK                                              0x00000008
#define PCTRL_UHA_MEM_LPSTATUS1_UHA1_DATA_RET_MEM_WG0_DS_ACK_SHIFT                                         4
#define PCTRL_UHA_MEM_LPSTATUS1_UHA1_DATA_RET_MEM_WG0_DS_ACK_MASK                                          0x00000010
#define PCTRL_UHA_MEM_LPSTATUS1_UHA1_DATA_MEM_WG1_DS_ACK_SHIFT                                             5
#define PCTRL_UHA_MEM_LPSTATUS1_UHA1_DATA_MEM_WG1_DS_ACK_MASK                                              0x00000020
#define PCTRL_UHA_MEM_LPSTATUS1_UHA1_DATA_MEM_WG2_DS_ACK_SHIFT                                             6
#define PCTRL_UHA_MEM_LPSTATUS1_UHA1_DATA_MEM_WG2_DS_ACK_MASK                                              0x00000040
#define PCTRL_UHA_MEM_LPSTATUS1_UHA1_DATA_MEM_WG3_DS_ACK_SHIFT                                             7
#define PCTRL_UHA_MEM_LPSTATUS1_UHA1_DATA_MEM_WG3_DS_ACK_MASK                                              0x00000080
#define PCTRL_UHA_MEM_LPSTATUS1_UHA1_TAG_RET_MEM_SD_ACK_SHIFT                                              8
#define PCTRL_UHA_MEM_LPSTATUS1_UHA1_TAG_RET_MEM_SD_ACK_MASK                                               0x00000100
#define PCTRL_UHA_MEM_LPSTATUS1_UHA1_TAG_RET_MEM_DS_ACK_SHIFT                                              9
#define PCTRL_UHA_MEM_LPSTATUS1_UHA1_TAG_RET_MEM_DS_ACK_MASK                                               0x00000200
#define PCTRL_UHA_MEM_LPSTATUS1_UHA1_DB_MEM_SD_ACK_SHIFT                                                   10
#define PCTRL_UHA_MEM_LPSTATUS1_UHA1_DB_MEM_SD_ACK_MASK                                                    0x00000400
#define PCTRL_UHA_MEM_LPSTATUS1_UHA1_DB_MEM_DS_ACK_SHIFT                                                   11
#define PCTRL_UHA_MEM_LPSTATUS1_UHA1_DB_MEM_DS_ACK_MASK                                                    0x00000800
#define PCTRL_UHA_MEM_LPSTATUS2                            0x187c
#define PCTRL_UHA_MEM_LPSTATUS2_UHA2_DATA_RET_MEM_WG0_SD_ACK_SHIFT                                         0
#define PCTRL_UHA_MEM_LPSTATUS2_UHA2_DATA_RET_MEM_WG0_SD_ACK_MASK                                          0x00000001
#define PCTRL_UHA_MEM_LPSTATUS2_UHA2_DATA_MEM_WG1_SD_ACK_SHIFT                                             1
#define PCTRL_UHA_MEM_LPSTATUS2_UHA2_DATA_MEM_WG1_SD_ACK_MASK                                              0x00000002
#define PCTRL_UHA_MEM_LPSTATUS2_UHA2_DATA_MEM_WG2_SD_ACK_SHIFT                                             2
#define PCTRL_UHA_MEM_LPSTATUS2_UHA2_DATA_MEM_WG2_SD_ACK_MASK                                              0x00000004
#define PCTRL_UHA_MEM_LPSTATUS2_UHA2_DATA_MEM_WG3_SD_ACK_SHIFT                                             3
#define PCTRL_UHA_MEM_LPSTATUS2_UHA2_DATA_MEM_WG3_SD_ACK_MASK                                              0x00000008
#define PCTRL_UHA_MEM_LPSTATUS2_UHA2_DATA_RET_MEM_WG0_DS_ACK_SHIFT                                         4
#define PCTRL_UHA_MEM_LPSTATUS2_UHA2_DATA_RET_MEM_WG0_DS_ACK_MASK                                          0x00000010
#define PCTRL_UHA_MEM_LPSTATUS2_UHA2_DATA_MEM_WG1_DS_ACK_SHIFT                                             5
#define PCTRL_UHA_MEM_LPSTATUS2_UHA2_DATA_MEM_WG1_DS_ACK_MASK                                              0x00000020
#define PCTRL_UHA_MEM_LPSTATUS2_UHA2_DATA_MEM_WG2_DS_ACK_SHIFT                                             6
#define PCTRL_UHA_MEM_LPSTATUS2_UHA2_DATA_MEM_WG2_DS_ACK_MASK                                              0x00000040
#define PCTRL_UHA_MEM_LPSTATUS2_UHA2_DATA_MEM_WG3_DS_ACK_SHIFT                                             7
#define PCTRL_UHA_MEM_LPSTATUS2_UHA2_DATA_MEM_WG3_DS_ACK_MASK                                              0x00000080
#define PCTRL_UHA_MEM_LPSTATUS2_UHA2_TAG_RET_MEM_SD_ACK_SHIFT                                              8
#define PCTRL_UHA_MEM_LPSTATUS2_UHA2_TAG_RET_MEM_SD_ACK_MASK                                               0x00000100
#define PCTRL_UHA_MEM_LPSTATUS2_UHA2_TAG_RET_MEM_DS_ACK_SHIFT                                              9
#define PCTRL_UHA_MEM_LPSTATUS2_UHA2_TAG_RET_MEM_DS_ACK_MASK                                               0x00000200
#define PCTRL_UHA_MEM_LPSTATUS2_UHA2_DB_MEM_SD_ACK_SHIFT                                                   10
#define PCTRL_UHA_MEM_LPSTATUS2_UHA2_DB_MEM_SD_ACK_MASK                                                    0x00000400
#define PCTRL_UHA_MEM_LPSTATUS2_UHA2_DB_MEM_DS_ACK_SHIFT                                                   11
#define PCTRL_UHA_MEM_LPSTATUS2_UHA2_DB_MEM_DS_ACK_MASK                                                    0x00000800
#define PCTRL_UHA_MEM_LPSTATUS3                            0x1880
#define PCTRL_UHA_MEM_LPSTATUS3_UHA3_DATA_RET_MEM_WG0_SD_ACK_SHIFT                                         0
#define PCTRL_UHA_MEM_LPSTATUS3_UHA3_DATA_RET_MEM_WG0_SD_ACK_MASK                                          0x00000001
#define PCTRL_UHA_MEM_LPSTATUS3_UHA3_DATA_MEM_WG1_SD_ACK_SHIFT                                             1
#define PCTRL_UHA_MEM_LPSTATUS3_UHA3_DATA_MEM_WG1_SD_ACK_MASK                                              0x00000002
#define PCTRL_UHA_MEM_LPSTATUS3_UHA3_DATA_MEM_WG2_SD_ACK_SHIFT                                             2
#define PCTRL_UHA_MEM_LPSTATUS3_UHA3_DATA_MEM_WG2_SD_ACK_MASK                                              0x00000004
#define PCTRL_UHA_MEM_LPSTATUS3_UHA3_DATA_MEM_WG3_SD_ACK_SHIFT                                             3
#define PCTRL_UHA_MEM_LPSTATUS3_UHA3_DATA_MEM_WG3_SD_ACK_MASK                                              0x00000008
#define PCTRL_UHA_MEM_LPSTATUS3_UHA3_DATA_RET_MEM_WG0_DS_ACK_SHIFT                                         4
#define PCTRL_UHA_MEM_LPSTATUS3_UHA3_DATA_RET_MEM_WG0_DS_ACK_MASK                                          0x00000010
#define PCTRL_UHA_MEM_LPSTATUS3_UHA3_DATA_MEM_WG1_DS_ACK_SHIFT                                             5
#define PCTRL_UHA_MEM_LPSTATUS3_UHA3_DATA_MEM_WG1_DS_ACK_MASK                                              0x00000020
#define PCTRL_UHA_MEM_LPSTATUS3_UHA3_DATA_MEM_WG2_DS_ACK_SHIFT                                             6
#define PCTRL_UHA_MEM_LPSTATUS3_UHA3_DATA_MEM_WG2_DS_ACK_MASK                                              0x00000040
#define PCTRL_UHA_MEM_LPSTATUS3_UHA3_DATA_MEM_WG3_DS_ACK_SHIFT                                             7
#define PCTRL_UHA_MEM_LPSTATUS3_UHA3_DATA_MEM_WG3_DS_ACK_MASK                                              0x00000080
#define PCTRL_UHA_MEM_LPSTATUS3_UHA3_TAG_RET_MEM_SD_ACK_SHIFT                                              8
#define PCTRL_UHA_MEM_LPSTATUS3_UHA3_TAG_RET_MEM_SD_ACK_MASK                                               0x00000100
#define PCTRL_UHA_MEM_LPSTATUS3_UHA3_TAG_RET_MEM_DS_ACK_SHIFT                                              9
#define PCTRL_UHA_MEM_LPSTATUS3_UHA3_TAG_RET_MEM_DS_ACK_MASK                                               0x00000200
#define PCTRL_UHA_MEM_LPSTATUS3_UHA3_DB_MEM_SD_ACK_SHIFT                                                   10
#define PCTRL_UHA_MEM_LPSTATUS3_UHA3_DB_MEM_SD_ACK_MASK                                                    0x00000400
#define PCTRL_UHA_MEM_LPSTATUS3_UHA3_DB_MEM_DS_ACK_SHIFT                                                   11
#define PCTRL_UHA_MEM_LPSTATUS3_UHA3_DB_MEM_DS_ACK_MASK                                                    0x00000800
#define PCTRL_DDR_ISOLATION_GROUP0                         0x1884
#define PCTRL_DDR_ISOLATION_GROUP0_SC_DDR_ISO_EN_SHIFT                                                     0
#define PCTRL_DDR_ISOLATION_GROUP0_SC_DDR_ISO_EN_MASK                                                      0x00000001
#define PCTRL_XRDC_POWER_GROUP0                            0x1888
#define PCTRL_XRDC_POWER_GROUP0_SC_XRDC_MTCMOS_EN_SHIFT                                                    0
#define PCTRL_XRDC_POWER_GROUP0_SC_XRDC_MTCMOS_EN_MASK                                                     0x00000001
#define PCTRL_XRDC_POWER_STATUS0                           0x188c
#define PCTRL_XRDC_POWER_STATUS0_XRDC_MTCMOS_ACK_SHIFT                                                     0
#define PCTRL_XRDC_POWER_STATUS0_XRDC_MTCMOS_ACK_MASK                                                      0x00000001
#define PCTRL_XRDC_ISOLATION_GROUP0                        0x1890
#define PCTRL_XRDC_ISOLATION_GROUP0_SC_XRDC_ISO_EN_SHIFT                                                   0
#define PCTRL_XRDC_ISOLATION_GROUP0_SC_XRDC_ISO_EN_MASK                                                    0x00000001
#define PCTRL_XRDC_MEM_LGROUP0                             0x1894
#define PCTRL_XRDC_MEM_LGROUP0_SC_XRDC_MEM_DS_SHIFT                                                        0
#define PCTRL_XRDC_MEM_LGROUP0_SC_XRDC_MEM_DS_MASK                                                         0x00000001
#define PCTRL_XRDC_MEM_LGROUP0_SC_XRDC_MEM_SD_SHIFT                                                        1
#define PCTRL_XRDC_MEM_LGROUP0_SC_XRDC_MEM_SD_MASK                                                         0x00000002
#define PCTRL_XRDC_MEM_LPSTATUS0                           0x1898
#define PCTRL_XRDC_MEM_LPSTATUS0_XRDC_MEM_DS_ACK_SHIFT                                                     0
#define PCTRL_XRDC_MEM_LPSTATUS0_XRDC_MEM_DS_ACK_MASK                                                      0x00000001
#define PCTRL_XRDC_MEM_LPSTATUS0_XRDC_MEM_SD_ACK_SHIFT                                                     1
#define PCTRL_XRDC_MEM_LPSTATUS0_XRDC_MEM_SD_ACK_MASK                                                      0x00000002
#define PCTRL_UHA_NOPENDING_0                              0x1c00
#define PCTRL_UHA_NOPENDING_0_UHA_NOPENDING_0_SHIFT                                                        0
#define PCTRL_UHA_NOPENDING_0_UHA_NOPENDING_0_MASK                                                         0x00000001
#define PCTRL_UHA_NOPENDING_1                              0x1c04
#define PCTRL_UHA_NOPENDING_1_UHA_NOPENDING_1_SHIFT                                                        0
#define PCTRL_UHA_NOPENDING_1_UHA_NOPENDING_1_MASK                                                         0x00000001
#define PCTRL_UHA_NOPENDING_2                              0x1c08
#define PCTRL_UHA_NOPENDING_2_UHA_NOPENDING_2_SHIFT                                                        0
#define PCTRL_UHA_NOPENDING_2_UHA_NOPENDING_2_MASK                                                         0x00000001
#define PCTRL_UHA_NOPENDING_3                              0x1c0c
#define PCTRL_UHA_NOPENDING_3_UHA_NOPENDING_3_SHIFT                                                        0
#define PCTRL_UHA_NOPENDING_3_UHA_NOPENDING_3_MASK                                                         0x00000001
#define PCTRL_SCE_COMM_ARPROT_CONFIG                       0x2000
#define PCTRL_SCE_COMM_ARPROT_CONFIG_SCE_COMM_ARPROT_CONFIG_SHIFT                                          0
#define PCTRL_SCE_COMM_ARPROT_CONFIG_SCE_COMM_ARPROT_CONFIG_MASK                                           0x00000003
#define PCTRL_SCE_COMM_AWPROT_CONFIG                       0x2004
#define PCTRL_SCE_COMM_AWPROT_CONFIG_SCE_COMM_AWPROT_CONFIG_SHIFT                                          0
#define PCTRL_SCE_COMM_AWPROT_CONFIG_SCE_COMM_AWPROT_CONFIG_MASK                                           0x00000003
#define PCTRL_SCE_COMM_ARQOS                               0x2008
#define PCTRL_SCE_COMM_ARQOS_SCE_COMM_ARQOS_SHIFT                                                          0
#define PCTRL_SCE_COMM_ARQOS_SCE_COMM_ARQOS_MASK                                                           0x00000007
#define PCTRL_SCE_COMM_AWQOS                               0x200c
#define PCTRL_SCE_COMM_AWQOS_SCE_COMM_AWQOS_SHIFT                                                          0
#define PCTRL_SCE_COMM_AWQOS_SCE_COMM_AWQOS_MASK                                                           0x00000007
#define PCTRL_PERIXRCC_NSFW_PERROR                         0x2050
#define PCTRL_PERIXRCC_NSFW_PERROR_PERIXRCC_NSFW_PERROR_SHIFT                                              0
#define PCTRL_PERIXRCC_NSFW_PERROR_PERIXRCC_NSFW_PERROR_MASK                                               0x00000001
#define PCTRL_PERIXRCC_NSFW_PMID                           0x2054
#define PCTRL_PERIXRCC_NSFW_PMID_PERIXRCC_NSFW_PMID_SHIFT                                                  0
#define PCTRL_PERIXRCC_NSFW_PMID_PERIXRCC_NSFW_PMID_MASK                                                   0x000000ff
#define PCTRL_PERIXRCC_NSFW_PADDR                          0x2058
#define PCTRL_PERIXRCC_NSFW_CLEAR                          0x205c
#define PCTRL_PERIXRCC_NSFW_CLEAR_PERIXRCC_NSFW_CLEAR_SHIFT                                                0
#define PCTRL_PERIDMA_NSFW_PERROR                          0x2060
#define PCTRL_PERIDMA_NSFW_PERROR_PERIDMA_NSFW_PERROR_SHIFT                                                0
#define PCTRL_PERIDMA_NSFW_PERROR_PERIDMA_NSFW_PERROR_MASK                                                 0x00000001
#define PCTRL_PERIDMA_NSFW_PMID                            0x2064
#define PCTRL_PERIDMA_NSFW_PMID_PERIDMA_NSFW_PMID_SHIFT                                                    0
#define PCTRL_PERIDMA_NSFW_PMID_PERIDMA_NSFW_PMID_MASK                                                     0x000000ff
#define PCTRL_PERIDMA_NSFW_PADDR                           0x2068
#define PCTRL_PERIDMA_NSFW_CLEAR                           0x206c
#define PCTRL_PERIDMA_NSFW_CLEAR_PERIDMA_NSFW_CLEAR_SHIFT                                                  0
#define PCTRL_PERI_SMMU_NSFW_PERROR                        0x2070
#define PCTRL_PERI_SMMU_NSFW_PERROR_PERI_SMMU_NSFW_PERROR_SHIFT                                            0
#define PCTRL_PERI_SMMU_NSFW_PERROR_PERI_SMMU_NSFW_PERROR_MASK                                             0x00000001
#define PCTRL_PERI_SMMU_NSFW_PMID                          0x2074
#define PCTRL_PERI_SMMU_NSFW_PMID_PERI_SMMU_NSFW_PMID_SHIFT                                                0
#define PCTRL_PERI_SMMU_NSFW_PMID_PERI_SMMU_NSFW_PMID_MASK                                                 0x000000ff
#define PCTRL_PERI_SMMU_NSFW_PADDR                         0x2078
#define PCTRL_PERI_SMMU_NSFW_CLEAR                         0x207c
#define PCTRL_PERI_SMMU_NSFW_CLEAR_PERI_SMMU_NSFW_CLEAR_SHIFT                                              0
#define PCTRL_PERICFG_NSFW_INNER_PERROR                    0x2080
#define PCTRL_PERICFG_NSFW_INNER_PERROR_PERICFG_NSFW_INNER_PERROR_SHIFT                                    0
#define PCTRL_PERICFG_NSFW_INNER_PERROR_PERICFG_NSFW_INNER_PERROR_MASK                                     0x00000001
#define PCTRL_PERICFG_NSFW_INNER_PMID                      0x2084
#define PCTRL_PERICFG_NSFW_INNER_PMID_PERICFG_NSFW_INNER_PMID_SHIFT                                        0
#define PCTRL_PERICFG_NSFW_INNER_PMID_PERICFG_NSFW_INNER_PMID_MASK                                         0x000000ff
#define PCTRL_PERICFG_NSFW_INNER_PADDR                     0x2088
#define PCTRL_PERICFG_NSFW_INNER_CLEAR                     0x208c
#define PCTRL_PERICFG_NSFW_INNER_CLEAR_PERICFG_NSFW_INNER_CLEAR_SHIFT                                      0
#define PCTRL_PERICFG_NSFW_OUTER_PERROR                    0x2090
#define PCTRL_PERICFG_NSFW_OUTER_PERROR_PERICFG_NSFW_OUTER_PERROR_SHIFT                                    0
#define PCTRL_PERICFG_NSFW_OUTER_PERROR_PERICFG_NSFW_OUTER_PERROR_MASK                                     0x00000001
#define PCTRL_PERICFG_NSFW_OUTER_PMID                      0x2094
#define PCTRL_PERICFG_NSFW_OUTER_PMID_PERICFG_NSFW_OUTER_PMID_SHIFT                                        0
#define PCTRL_PERICFG_NSFW_OUTER_PMID_PERICFG_NSFW_OUTER_PMID_MASK                                         0x000000ff
#define PCTRL_PERICFG_NSFW_OUTER_PADDR                     0x2098
#define PCTRL_PERICFG_NSFW_OUTER_CLEAR                     0x209c
#define PCTRL_PERICFG_NSFW_OUTER_CLEAR_PERICFG_NSFW_OUTER_CLEAR_SHIFT                                      0
#define PCTRL_XCTRLCPU_M3_NMI                              0x2100
#define PCTRL_XCTRLCPU_M3_NMI_XCTRLCPU_M3_NMI_SHIFT                                                        0
#define PCTRL_XCTRLCPU_M3_NMI_XCTRLCPU_M3_NMI_MASK                                                         0x00000001
#define PCTRL_DBG_ETR_AWQOS                                0x2104
#define PCTRL_DBG_ETR_AWQOS_DBG_ETR_AWQOS_SHIFT                                                            0
#define PCTRL_DBG_ETR_AWQOS_DBG_ETR_AWQOS_MASK                                                             0x00000007
#define PCTRL_SATCOM_APB_NF_PERROR_ERROR                   0x2108
#define PCTRL_SATCOM_APB_NF_PERROR_ERROR_SATCOM_APB_NF_PERROR_ERROR_SHIFT                                  0
#define PCTRL_SATCOM_APB_NF_PERROR_ERROR_SATCOM_APB_NF_PERROR_ERROR_MASK                                   0x00000001
#define PCTRL_SATCOM_APB_NF_PERROR_MID                     0x210c
#define PCTRL_SATCOM_APB_NF_PERROR_MID_SATCOM_APB_NF_PERROR_MID_SHIFT                                      0
#define PCTRL_SATCOM_APB_NF_PERROR_MID_SATCOM_APB_NF_PERROR_MID_MASK                                       0x000000ff
#define PCTRL_SATCOM_APB_NF_PERROR_ADDR                    0x2110
#define PCTRL_SATCOM_APB_NF_CLEAR                          0x2114
#define PCTRL_SATCOM_APB_NF_CLEAR_SATCOM_APB_NF_CLEAR_SHIFT                                                0
#define PCTRL_SATCOM_AXI_NF_AWERROR_ERROR                  0x2118
#define PCTRL_SATCOM_AXI_NF_AWERROR_ERROR_SATCOM_AXI_NF_AWERROR_ERROR_SHIFT                                0
#define PCTRL_SATCOM_AXI_NF_AWERROR_ERROR_SATCOM_AXI_NF_AWERROR_ERROR_MASK                                 0x00000001
#define PCTRL_SATCOM_AXI_NF_AWERROR_MID                    0x211c
#define PCTRL_SATCOM_AXI_NF_AWERROR_MID_SATCOM_AXI_NF_AWERROR_MID_SHIFT                                    0
#define PCTRL_SATCOM_AXI_NF_AWERROR_MID_SATCOM_AXI_NF_AWERROR_MID_MASK                                     0x000000ff
#define PCTRL_SATCOM_AXI_NF_AWERROR_ADDR                   0x2120
#define PCTRL_SATCOM_AXI_NF_CLEAR                          0x2124
#define PCTRL_SATCOM_AXI_NF_CLEAR_SATCOM_AXI_NF_CLEAR_SHIFT                                                0
#define PCTRL_SATCOM_AXI_NF_ARERROR_ERROR                  0x2128
#define PCTRL_SATCOM_AXI_NF_ARERROR_ERROR_SATCOM_AXI_NF_ARERROR_ERROR_SHIFT                                0
#define PCTRL_SATCOM_AXI_NF_ARERROR_ERROR_SATCOM_AXI_NF_ARERROR_ERROR_MASK                                 0x00000001
#define PCTRL_SATCOM_AXI_NF_ARERROR_MID                    0x212c
#define PCTRL_SATCOM_AXI_NF_ARERROR_MID_SATCOM_AXI_NF_ARERROR_MID_SHIFT                                    0
#define PCTRL_SATCOM_AXI_NF_ARERROR_MID_SATCOM_AXI_NF_ARERROR_MID_MASK                                     0x000000ff
#define PCTRL_SATCOM_AXI_NF_ARERROR_ADDR                   0x2130
#define PCTRL_BROADCAST_DDRCFG_SEL                         0x21a0
#define PCTRL_BROADCAST_DDRCFG_SEL_BROADCAST_DDRCFG_SEL_SHIFT                                              0
#define PCTRL_BROADCAST_DDRCFG_SEL_BROADCAST_DDRCFG_SEL_MASK                                               0x0000000f
#define PCTRL_CPU_MEM_LGROUP0                              0x2200
#define PCTRL_CPU_MEM_LGROUP0_SC_CPU_TOP_MEM_DS_SHIFT                                                      0
#define PCTRL_CPU_MEM_LGROUP0_SC_CPU_TOP_MEM_DS_MASK                                                       0x00000001
#define PCTRL_CPU_MEM_LGROUP0_SC_CPU_TOP_MEM_SD_SHIFT                                                      1
#define PCTRL_CPU_MEM_LGROUP0_SC_CPU_TOP_MEM_SD_MASK                                                       0x00000002
#define PCTRL_CPU_MEM_LPCSTATUS0                           0x2204
#define PCTRL_CPU_MEM_LPCSTATUS0_CPU_TOP_MEM_DS_ACK_SHIFT                                                  0
#define PCTRL_CPU_MEM_LPCSTATUS0_CPU_TOP_MEM_DS_ACK_MASK                                                   0x00000001
#define PCTRL_CPU_MEM_LPCSTATUS0_CPU_TOP_MEM_SD_ACK_SHIFT                                                  1
#define PCTRL_CPU_MEM_LPCSTATUS0_CPU_TOP_MEM_SD_ACK_MASK                                                   0x00000002
#define PCTRL_INTR_TO_XCTRL_DDR_MASK_EN_S                  0x2300
#define PCTRL_INTR_TO_XCTRL_DDR_MASK_EN_S_INTR_TO_XCTRL_DDR_27_MASK_EN_SHIFT                               0
#define PCTRL_INTR_TO_XCTRL_DDR_MASK_EN_S_INTR_TO_XCTRL_DDR_27_MASK_EN_MASK                                0x00000001
#define PCTRL_INTR_TO_XCTRL_DDR_MASK_EN_S_INTR_TO_XCTRL_DDR_3_MASK_EN_SHIFT                                1
#define PCTRL_INTR_TO_XCTRL_DDR_MASK_EN_S_INTR_TO_XCTRL_DDR_3_MASK_EN_MASK                                 0x00000002
#define PCTRL_INTR_TO_XCTRL_DDR_MASK_EN_S_INTR_TO_XCTRL_DDR_4_MASK_EN_SHIFT                                2
#define PCTRL_INTR_TO_XCTRL_DDR_MASK_EN_S_INTR_TO_XCTRL_DDR_4_MASK_EN_MASK                                 0x00000004
#define PCTRL_INTR_TO_XCTRL_DDR_MASK_ST_S                  0x2304
#define PCTRL_INTR_TO_XCTRL_DDR_MASK_ST_S_INTR_TO_XCTRL_DDR_27_MASK_STATUS_SHIFT                           0
#define PCTRL_INTR_TO_XCTRL_DDR_MASK_ST_S_INTR_TO_XCTRL_DDR_27_MASK_STATUS_MASK                            0x00000001
#define PCTRL_INTR_TO_XCTRL_DDR_MASK_ST_S_INTR_TO_XCTRL_DDR_3_MASK_STATUS_SHIFT                            1
#define PCTRL_INTR_TO_XCTRL_DDR_MASK_ST_S_INTR_TO_XCTRL_DDR_3_MASK_STATUS_MASK                             0x00000002
#define PCTRL_INTR_TO_XCTRL_DDR_MASK_ST_S_INTR_TO_XCTRL_DDR_4_MASK_STATUS_SHIFT                            2
#define PCTRL_INTR_TO_XCTRL_DDR_MASK_ST_S_INTR_TO_XCTRL_DDR_4_MASK_STATUS_MASK                             0x00000004
#define PCTRL_INTR_TO_XCTRL_DDR_RAW_ST_S                   0x2308
#define PCTRL_INTR_TO_XCTRL_DDR_RAW_ST_S_INTR_TO_XCTRL_DDR_27_RAW_STATUS_SHIFT                             0
#define PCTRL_INTR_TO_XCTRL_DDR_RAW_ST_S_INTR_TO_XCTRL_DDR_27_RAW_STATUS_MASK                              0x00000001
#define PCTRL_INTR_TO_XCTRL_DDR_RAW_ST_S_INTR_TO_XCTRL_DDR_3_RAW_STATUS_SHIFT                              1
#define PCTRL_INTR_TO_XCTRL_DDR_RAW_ST_S_INTR_TO_XCTRL_DDR_3_RAW_STATUS_MASK                               0x00000002
#define PCTRL_INTR_TO_XCTRL_DDR_RAW_ST_S_INTR_TO_XCTRL_DDR_4_RAW_STATUS_SHIFT                              2
#define PCTRL_INTR_TO_XCTRL_DDR_RAW_ST_S_INTR_TO_XCTRL_DDR_4_RAW_STATUS_MASK                               0x00000004
#define PCTRL_INTR_TO_ACPU_MASK_EN_S                       0x230c
#define PCTRL_INTR_TO_ACPU_MASK_EN_S_INTR_TO_ACPU_90_MASK_EN_SHIFT                                         0
#define PCTRL_INTR_TO_ACPU_MASK_EN_S_INTR_TO_ACPU_90_MASK_EN_MASK                                          0x00000001
#define PCTRL_INTR_TO_ACPU_MASK_EN_S_INTR_TO_ACPU_116_MASK_EN_SHIFT                                        1
#define PCTRL_INTR_TO_ACPU_MASK_EN_S_INTR_TO_ACPU_116_MASK_EN_MASK                                         0x00000002
#define PCTRL_INTR_TO_ACPU_MASK_EN_S_INTR_TO_ACPU_117_MASK_EN_SHIFT                                        2
#define PCTRL_INTR_TO_ACPU_MASK_EN_S_INTR_TO_ACPU_117_MASK_EN_MASK                                         0x00000004
#define PCTRL_INTR_TO_ACPU_MASK_ST_S                       0x2310
#define PCTRL_INTR_TO_ACPU_MASK_ST_S_INTR_TO_ACPU_90_MASK_STATUS_SHIFT                                     0
#define PCTRL_INTR_TO_ACPU_MASK_ST_S_INTR_TO_ACPU_90_MASK_STATUS_MASK                                      0x00000001
#define PCTRL_INTR_TO_ACPU_MASK_ST_S_INTR_TO_ACPU_116_MASK_STATUS_SHIFT                                    1
#define PCTRL_INTR_TO_ACPU_MASK_ST_S_INTR_TO_ACPU_116_MASK_STATUS_MASK                                     0x00000002
#define PCTRL_INTR_TO_ACPU_MASK_ST_S_INTR_TO_ACPU_117_MASK_STATUS_SHIFT                                    2
#define PCTRL_INTR_TO_ACPU_MASK_ST_S_INTR_TO_ACPU_117_MASK_STATUS_MASK                                     0x00000004
#define PCTRL_INTR_TO_ACPU_RAW_STATUS                      0x2314
#define PCTRL_INTR_TO_ACPU_RAW_STATUS_INTR_TO_ACPU_90_RAW_STATUS_SHIFT                                     0
#define PCTRL_INTR_TO_ACPU_RAW_STATUS_INTR_TO_ACPU_90_RAW_STATUS_MASK                                      0x00000001
#define PCTRL_INTR_TO_ACPU_RAW_STATUS_INTR_TO_ACPU_116_RAW_STATUS_SHIFT                                    1
#define PCTRL_INTR_TO_ACPU_RAW_STATUS_INTR_TO_ACPU_116_RAW_STATUS_MASK                                     0x00000002
#define PCTRL_INTR_TO_ACPU_RAW_STATUS_INTR_TO_ACPU_117_RAW_STATUS_SHIFT                                    2
#define PCTRL_INTR_TO_ACPU_RAW_STATUS_INTR_TO_ACPU_117_RAW_STATUS_MASK                                     0x00000004
#define PCTRL_INTR_MERGE_TO_ACPU_503_MASK_EN               0x2318
#define PCTRL_INTR_MERGE_TO_ACPU_503_MASK_EN_INTR_MERGE_TO_ACPU_503_MASK_EN_SHIFT                          0
#define PCTRL_INTR_MERGE_TO_ACPU_503_MASK_EN_INTR_MERGE_TO_ACPU_503_MASK_EN_MASK                           0x000007ff
#define PCTRL_INTR_MERGE_TO_ACPU_503_MASK_STATUS           0x231c
#define PCTRL_INTR_MERGE_TO_ACPU_503_MASK_STATUS_INTR_MERGE_TO_ACPU_503_MASK_STATUS_SHIFT                  0
#define PCTRL_INTR_MERGE_TO_ACPU_503_MASK_STATUS_INTR_MERGE_TO_ACPU_503_MASK_STATUS_MASK                   0x000007ff
#define PCTRL_INTR_MERGE_TO_ACPU_503_RAW_STATUS            0x2320
#define PCTRL_INTR_MERGE_TO_ACPU_503_RAW_STATUS_INTR_MERGE_TO_ACPU_503_RAW_STATUS_SHIFT                    0
#define PCTRL_INTR_MERGE_TO_ACPU_503_RAW_STATUS_INTR_MERGE_TO_ACPU_503_RAW_STATUS_MASK                     0x000007ff
#define PCTRL_INTR_TO_XCTRL_CPU_102_MASK_EN                0x2324
#define PCTRL_INTR_TO_XCTRL_CPU_102_MASK_EN_INTR_TO_XCTRL_CPU_102_MASK_EN_SHIFT                            0
#define PCTRL_INTR_TO_XCTRL_CPU_102_MASK_EN_INTR_TO_XCTRL_CPU_102_MASK_EN_MASK                             0x00000001
#define PCTRL_INTR_TO_XCTRL_CPU_102_MASK_STATUS            0x2328
#define PCTRL_INTR_TO_XCTRL_CPU_102_MASK_STATUS_INTR_TO_XCTRL_CPU_102_MASK_STATUS_SHIFT                    0
#define PCTRL_INTR_TO_XCTRL_CPU_102_MASK_STATUS_INTR_TO_XCTRL_CPU_102_MASK_STATUS_MASK                     0x00000001
#define PCTRL_INTR_TO_XCTRL_CPU_102_RAW_STATUS             0x232c
#define PCTRL_INTR_TO_XCTRL_CPU_102_RAW_STATUS_INTR_TO_XCTRL_CPU_102_RAW_STATUS_SHIFT                      0
#define PCTRL_INTR_TO_XCTRL_CPU_102_RAW_STATUS_INTR_TO_XCTRL_CPU_102_RAW_STATUS_MASK                       0x00000001
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_108_MASK_EN          0x2330
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_108_MASK_EN_INTR_MERGE_TO_XCTRL_CPU_108_MASK_EN_SHIFT                0
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_108_MASK_EN_INTR_MERGE_TO_XCTRL_CPU_108_MASK_EN_MASK                 0x0000003f
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_108_MASK_STATUS      0x2334
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_108_MASK_STATUS_INTR_MERGE_TO_XCTRL_CPU_108_MASK_STATUS_SHIFT        0
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_108_MASK_STATUS_INTR_MERGE_TO_XCTRL_CPU_108_MASK_STATUS_MASK         0x0000003f
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_108_RAW_STATUS       0x2338
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_108_RAW_STATUS_INTR_MERGE_TO_XCTRL_CPU_108_RAW_STATUS_SHIFT          0
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_108_RAW_STATUS_INTR_MERGE_TO_XCTRL_CPU_108_RAW_STATUS_MASK           0x0000003f
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_209_MASK_EN          0x233c
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_209_MASK_EN_INTR_MERGE_TO_XCTRL_CPU_209_MASK_EN_SHIFT                0
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_209_MASK_EN_INTR_MERGE_TO_XCTRL_CPU_209_MASK_EN_MASK                 0x000000ff
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_209_MASK_STATUS      0x2340
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_209_MASK_STATUS_INTR_MERGE_TO_XCTRL_CPU_209_MASK_STATUS_SHIFT        0
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_209_MASK_STATUS_INTR_MERGE_TO_XCTRL_CPU_209_MASK_STATUS_MASK         0x000000ff
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_209_RAW_STATUS       0x2344
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_209_RAW_STATUS_INTR_MERGE_TO_XCTRL_CPU_209_RAW_STATUS_SHIFT          0
#define PCTRL_INTR_MERGE_TO_XCTRL_CPU_209_RAW_STATUS_INTR_MERGE_TO_XCTRL_CPU_209_RAW_STATUS_MASK           0x000000ff
#define PCTRL_INTR_MERGE_TO_ACPU_552_MASK_EN               0x2348
#define PCTRL_INTR_MERGE_TO_ACPU_552_MASK_EN_INTR_MERGE_TO_ACPU_552_MASK_EN_SHIFT                          0
#define PCTRL_INTR_MERGE_TO_ACPU_552_MASK_EN_INTR_MERGE_TO_ACPU_552_MASK_EN_MASK                           0x0000003f
#define PCTRL_INTR_MERGE_TO_ACPU_552_MASK_STATUS           0x234c
#define PCTRL_INTR_MERGE_TO_ACPU_552_MASK_STATUS_INTR_MERGE_TO_ACPU_552_MASK_STATUS_SHIFT                  0
#define PCTRL_INTR_MERGE_TO_ACPU_552_MASK_STATUS_INTR_MERGE_TO_ACPU_552_MASK_STATUS_MASK                   0x0000003f
#define PCTRL_INTR_MERGE_TO_ACPU_552_RAW_STATUS            0x2350
#define PCTRL_INTR_MERGE_TO_ACPU_552_RAW_STATUS_INTR_MERGE_TO_ACPU_552_RAW_STATUS_SHIFT                    0
#define PCTRL_INTR_MERGE_TO_ACPU_552_RAW_STATUS_INTR_MERGE_TO_ACPU_552_RAW_STATUS_MASK                     0x0000003f
#define PCTRL_TIMER_S_EN                                   0x3000
#define PCTRL_TIMER_S_EN_TIMER_S_EN_SHIFT                                                                  0
#define PCTRL_TIMER_S_EN_TIMER_S_EN_MASK                                                                   0x000000ff
#define PCTRL_TIMER_S_PAUSE                                0x3004
#define PCTRL_TIMER_S_PAUSE_PERI_TIMER_S_1_PAUSE_SHIFT                                                     0
#define PCTRL_TIMER_S_PAUSE_PERI_TIMER_S_1_PAUSE_MASK                                                      0x00000001
#define PCTRL_TIMER_S_PAUSE_PERI_TIMER_S_2_PAUSE_SHIFT                                                     1
#define PCTRL_TIMER_S_PAUSE_PERI_TIMER_S_2_PAUSE_MASK                                                      0x00000002
#define PCTRL_TIMER_S_PAUSE_PERI_TIMER_S_3_PAUSE_SHIFT                                                     2
#define PCTRL_TIMER_S_PAUSE_PERI_TIMER_S_3_PAUSE_MASK                                                      0x00000004
#define PCTRL_TIMER_S_PAUSE_PERI_TIMER_S_4_PAUSE_SHIFT                                                     3
#define PCTRL_TIMER_S_PAUSE_PERI_TIMER_S_4_PAUSE_MASK                                                      0x00000008
#define PCTRL_WDT_S_PAUSE                                  0x3008
#define PCTRL_WDT_S_PAUSE_PERI_WDT2_PAUSE_SHIFT                                                            0
#define PCTRL_WDT_S_PAUSE_PERI_WDT2_PAUSE_MASK                                                             0x00000001
#define PCTRL_WDT_S_PAUSE_PERI_WDT3_PAUSE_SHIFT                                                            1
#define PCTRL_WDT_S_PAUSE_PERI_WDT3_PAUSE_MASK                                                             0x00000002
#define PCTRL_PMPU_BYPASS_PCTRL                            0x3020
#define PCTRL_PMPU_BYPASS_PCTRL_PMPU_BYPASS_PCTRL_SHIFT                                                    0
#define PCTRL_PMPU_BYPASS_PCTRL_PMPU_BYPASS_PCTRL_MASK                                                     0x0000000f
#define PCTRL_XCTRL_CPU_STATUS                             0x3030
#define PCTRL_XCTRL_DDR_STATUS                             0x3034
#define PCTRL_TESTPIN_SEL_CFG_PCTRL                        0x3050
#define PCTRL_TESTPIN_PERICFG_SEL                          0x3054
#define PCTRL_TESTPIN_PERICFG_SEL_TESTPIN_PERICFG_SEL_SHIFT                                                0
#define PCTRL_TESTPIN_PERICFG_SEL_TESTPIN_PERICFG_SEL_MASK                                                 0x0000000f
#define PCTRL_SCE_SEC_ARPROT_CONFIG                        0x3100
#define PCTRL_SCE_SEC_ARPROT_CONFIG_SCE_SEC_ARPROT_CONFIG_SHIFT                                            0
#define PCTRL_SCE_SEC_ARPROT_CONFIG_SCE_SEC_ARPROT_CONFIG_MASK                                             0x00000003
#define PCTRL_SCE_SEC_AWPROT_CONFIG                        0x3104
#define PCTRL_SCE_SEC_AWPROT_CONFIG_SCE_SEC_AWPROT_CONFIG_SHIFT                                            0
#define PCTRL_SCE_SEC_AWPROT_CONFIG_SCE_SEC_AWPROT_CONFIG_MASK                                             0x00000003
#define PCTRL_SCE_SEC_ARQOS                                0x3108
#define PCTRL_SCE_SEC_ARQOS_SCE_SEC_ARQOS_SHIFT                                                            0
#define PCTRL_SCE_SEC_ARQOS_SCE_SEC_ARQOS_MASK                                                             0x00000007
#define PCTRL_SCE_SEC_AWQOS                                0x310c
#define PCTRL_SCE_SEC_AWQOS_SCE_SEC_AWQOS_SHIFT                                                            0
#define PCTRL_SCE_SEC_AWQOS_SCE_SEC_AWQOS_MASK                                                             0x00000007
#define PCTRL_SYS_CUB_SCRAM                                0x3110
#define PCTRL_SYS_CUB_SCRAM_DMC_INTLV_MODE_SHIFT                                                           0
#define PCTRL_SYS_CUB_SCRAM_DMC_INTLV_MODE_MASK                                                            0x00000003
#define PCTRL_UB_AA_ADDR_SCRB_SEL                          0x3114
#define PCTRL_UB_AA_ADDR_SCRB_SEL_UB_AA_ADDR_SCRB_SEL_SHIFT                                                0
#define PCTRL_UB_AA_ADDR_SCRB_SEL_UB_AA_ADDR_SCRB_SEL_MASK                                                 0x00000001
#define PCTRL_UB_DDR_TYPE                                  0x3118
#define PCTRL_UB_DDR_TYPE_UB_DDR_TYPE_SHIFT                                                                0
#define PCTRL_UB_DDR_TYPE_UB_DDR_TYPE_MASK                                                                 0x00000001
#define PCTRL_UB_PHMA_EN                                   0x311c
#define PCTRL_UB_PHMA_EN_UB_PHMA_EN_SHIFT                                                                  0
#define PCTRL_UB_PHMA_EN_UB_PHMA_EN_MASK                                                                   0x00000001
#define PCTRL_UB_SUBCHN_BIT_ID                             0x3120
#define PCTRL_UB_SUBCHN_BIT_ID_UB_SUBCHN_BIT_ID_SHIFT                                                      0
#define PCTRL_UB_SUBCHN_BIT_ID_UB_SUBCHN_BIT_ID_MASK                                                       0x0000003f
#define PCTRL_UB_PHMA_SPACE                                0x3124
#define PCTRL_UB_PHMA_SPACE_UB_PHMA_SPACE_SHIFT                                                            0
#define PCTRL_UB_PHMA_SPACE_UB_PHMA_SPACE_MASK                                                             0x000000ff
#define PCTRL_UB_DDR_SPACE                                 0x3128
#define PCTRL_UB_DDR_SPACE_UB_DDR_SPACE_SHIFT                                                              0
#define PCTRL_UB_DDR_SPACE_UB_DDR_SPACE_MASK                                                               0x000000ff
#define PCTRL_UB_SUBCHN_ADDR_MASK_L                        0x312c
#define PCTRL_UB_SUBCHN_ADDR_MASK_H                        0x3130
#define PCTRL_UB_SUBCHN_ADDR_MASK_H_UB_SUBCHN_ADDR_MASK_H_SHIFT                                            0
#define PCTRL_UB_SUBCHN_ADDR_MASK_H_UB_SUBCHN_ADDR_MASK_H_MASK                                             0x0000003f
#define PCTRL_UB_SUBCHN_SCRB_EN                            0x3134
#define PCTRL_UB_SUBCHN_SCRB_EN_UB_SUBCHN_SCRB_EN_SHIFT                                                    0
#define PCTRL_UB_SUBCHN_SCRB_EN_UB_SUBCHN_SCRB_EN_MASK                                                     0x00000001
#define PCTRL_SYSCUB_PAXC_TMO_EN                           0x3138
#define PCTRL_SYSCUB_PAXC_TMO_EN_SYSCUB_PAXC_TMO_EN_SHIFT                                                  0
#define PCTRL_SYSCUB_PAXC_TMO_EN_SYSCUB_PAXC_TMO_EN_MASK                                                   0x00000001
#define PCTRL_GPU_PAXC_TMO_EN                              0x313c
#define PCTRL_GPU_PAXC_TMO_EN_GPU_PAXC_TMO_EN_SHIFT                                                        0
#define PCTRL_GPU_PAXC_TMO_EN_GPU_PAXC_TMO_EN_MASK                                                         0x00000001
#define PCTRL_DISPCUB_PAXC_TMO_EN                          0x3140
#define PCTRL_DISPCUB_PAXC_TMO_EN_DISPCUB_PAXC_TMO_EN_SHIFT                                                0
#define PCTRL_DISPCUB_PAXC_TMO_EN_DISPCUB_PAXC_TMO_EN_MASK                                                 0x00000001
#define PCTRL_M1CUB_PAXC_TMO_EN                            0x3144
#define PCTRL_M1CUB_PAXC_TMO_EN_M1CUB_PAXC_TMO_EN_SHIFT                                                    0
#define PCTRL_M1CUB_PAXC_TMO_EN_M1CUB_PAXC_TMO_EN_MASK                                                     0x00000001
#define PCTRL_M2CUB_PAXC_TMO_EN                            0x3148
#define PCTRL_M2CUB_PAXC_TMO_EN_M2CUB_PAXC_TMO_EN_SHIFT                                                    0
#define PCTRL_M2CUB_PAXC_TMO_EN_M2CUB_PAXC_TMO_EN_MASK                                                     0x00000001
#define PCTRL_CPU_CUB_S_PWR_SYS_REQ                        0x314c
#define PCTRL_CPU_CUB_S_PWR_SYS_REQ_CPU_CUB_S_PWR_SYS_REQ_SHIFT                                            0
#define PCTRL_CPU_CUB_S_PWR_SYS_REQ_CPU_CUB_S_PWR_SYS_REQ_MASK                                             0x00000001
#define PCTRL_CPU_CUB_S_PWR_SYS_ACK                        0x3150
#define PCTRL_CPU_CUB_S_PWR_SYS_ACK_CPU_CUB_S_PWR_SYS_ACK_SHIFT                                            0
#define PCTRL_CPU_CUB_S_PWR_SYS_ACK_CPU_CUB_S_PWR_SYS_ACK_MASK                                             0x00000001
#define PCTRL_SYSMEM01_PWR_SYS_REQ                         0x3154
#define PCTRL_SYSMEM01_PWR_SYS_REQ_SYSMEM01_PWR_SYS_REQ_SHIFT                                              0
#define PCTRL_SYSMEM01_PWR_SYS_REQ_SYSMEM01_PWR_SYS_REQ_MASK                                               0x00000001
#define PCTRL_SYSMEM01_PWR_SYS_ACK                         0x3158
#define PCTRL_SYSMEM01_PWR_SYS_ACK_SYSMEM01_PWR_SYS_ACK_SHIFT                                              0
#define PCTRL_SYSMEM01_PWR_SYS_ACK_SYSMEM01_PWR_SYS_ACK_MASK                                               0x00000001
#define PCTRL_SYSMEM23_PWR_SYS_REQ                         0x315c
#define PCTRL_SYSMEM23_PWR_SYS_REQ_SYSMEM23_PWR_SYS_REQ_SHIFT                                              0
#define PCTRL_SYSMEM23_PWR_SYS_REQ_SYSMEM23_PWR_SYS_REQ_MASK                                               0x00000001
#define PCTRL_SYSMEM23_PWR_SYS_ACK                         0x3160
#define PCTRL_SYSMEM23_PWR_SYS_ACK_SYSMEM23_PWR_SYS_ACK_SHIFT                                              0
#define PCTRL_SYSMEM23_PWR_SYS_ACK_SYSMEM23_PWR_SYS_ACK_MASK                                               0x00000001
#define PCTRL_DISP_CUB_PWR_SYS_REQ                         0x3164
#define PCTRL_DISP_CUB_PWR_SYS_REQ_DISP_CUB_PWR_SYS_REQ_SHIFT                                              0
#define PCTRL_DISP_CUB_PWR_SYS_REQ_DISP_CUB_PWR_SYS_REQ_MASK                                               0x00000001
#define PCTRL_DISP_CUB_PWR_SYS_ACK                         0x3168
#define PCTRL_DISP_CUB_PWR_SYS_ACK_DISP_CUB_PWR_SYS_ACK_SHIFT                                              0
#define PCTRL_DISP_CUB_PWR_SYS_ACK_DISP_CUB_PWR_SYS_ACK_MASK                                               0x00000001
#define PCTRL_M1CUB_PWR_SYS_REQ                            0x316c
#define PCTRL_M1CUB_PWR_SYS_REQ_M1CUB_PWR_SYS_REQ_SHIFT                                                    0
#define PCTRL_M1CUB_PWR_SYS_REQ_M1CUB_PWR_SYS_REQ_MASK                                                     0x00000001
#define PCTRL_M1CUB_PWR_SYS_REQ_M1CUB_PWR_SYS_REQ_IN_SYSCUB_SHIFT                                          1
#define PCTRL_M1CUB_PWR_SYS_REQ_M1CUB_PWR_SYS_REQ_IN_SYSCUB_MASK                                           0x00000002
#define PCTRL_M1CUB_PWR_SYS_ACK                            0x3170
#define PCTRL_M1CUB_PWR_SYS_ACK_M1CUB_PWR_SYS_ACK_SHIFT                                                    0
#define PCTRL_M1CUB_PWR_SYS_ACK_M1CUB_PWR_SYS_ACK_MASK                                                     0x00000001
#define PCTRL_M1CUB_PWR_SYS_ACK_IN_SYSCUB                  0x3174
#define PCTRL_M1CUB_PWR_SYS_ACK_IN_SYSCUB_M1CUB_PWR_SYS_ACK_IN_SYSCUB_SHIFT                                0
#define PCTRL_M1CUB_PWR_SYS_ACK_IN_SYSCUB_M1CUB_PWR_SYS_ACK_IN_SYSCUB_MASK                                 0x00000001
#define PCTRL_M2CUB_PWR_SYS_REQ                            0x3178
#define PCTRL_M2CUB_PWR_SYS_REQ_M2CUB_PWR_SYS_REQ_SHIFT                                                    0
#define PCTRL_M2CUB_PWR_SYS_REQ_M2CUB_PWR_SYS_REQ_MASK                                                     0x00000001
#define PCTRL_M2CUB_PWR_SYS_ACK                            0x317c
#define PCTRL_M2CUB_PWR_SYS_ACK_M2CUB_PWR_SYS_ACK_SHIFT                                                    0
#define PCTRL_M2CUB_PWR_SYS_ACK_M2CUB_PWR_SYS_ACK_MASK                                                     0x00000001
#define PCTRL_GPU_CUB_PWR_SYS_REQ                          0x3180
#define PCTRL_GPU_CUB_PWR_SYS_REQ_GPU_CUB_PWR_SYS_REQ_SHIFT                                                0
#define PCTRL_GPU_CUB_PWR_SYS_REQ_GPU_CUB_PWR_SYS_REQ_MASK                                                 0x00000001
#define PCTRL_GPU_CUB_PWR_SYS_ACK                          0x3184
#define PCTRL_GPU_CUB_PWR_SYS_ACK_GPU_CUB_PWR_SYS_ACK_SHIFT                                                0
#define PCTRL_GPU_CUB_PWR_SYS_ACK_GPU_CUB_PWR_SYS_ACK_MASK                                                 0x00000001
#define PCTRL_SYSCUB_PWR_SYS_REQ                           0x3188
#define PCTRL_SYSCUB_PWR_SYS_REQ_SYSCUB_PWR_SYS_REQ_SHIFT                                                  0
#define PCTRL_SYSCUB_PWR_SYS_REQ_SYSCUB_PWR_SYS_REQ_MASK                                                   0x00000001
#define PCTRL_SYSCUB_PWR_SYS_ACK                           0x318c
#define PCTRL_SYSCUB_PWR_SYS_ACK_SYSCUB_PWR_SYS_ACK_SHIFT                                                  0
#define PCTRL_SYSCUB_PWR_SYS_ACK_SYSCUB_PWR_SYS_ACK_MASK                                                   0x00000001
#define PCTRL_GPUCUB_LPSYNC_CLK_GT_BYPASS                  0x3190
#define PCTRL_GPUCUB_LPSYNC_CLK_GT_BYPASS_GPUCUB_LPSYNC_CLK_GT_BYPASS_SHIFT                                0
#define PCTRL_GPUCUB_LPSYNC_CLK_GT_BYPASS_GPUCUB_LPSYNC_CLK_GT_BYPASS_MASK                                 0x00000001
#define PCTRL_DISPCUB_LPSYNC_CLK_GT_BYPASS                 0x3194
#define PCTRL_DISPCUB_LPSYNC_CLK_GT_BYPASS_DISPCUB_LPSYNC_CLK_GT_BYPASS_SHIFT                              0
#define PCTRL_DISPCUB_LPSYNC_CLK_GT_BYPASS_DISPCUB_LPSYNC_CLK_GT_BYPASS_MASK                               0x00000001
#define PCTRL_M1CUB_LPSYNC_CLK_GT_BYPASS                   0x3198
#define PCTRL_M1CUB_LPSYNC_CLK_GT_BYPASS_M1CUB_LPSYNC_CLK_GT_BYPASS_SHIFT                                  0
#define PCTRL_M1CUB_LPSYNC_CLK_GT_BYPASS_M1CUB_LPSYNC_CLK_GT_BYPASS_MASK                                   0x00000001
#define PCTRL_M2CUB_LPSYNC_CLK_GT_BYPASS                   0x319c
#define PCTRL_M2CUB_LPSYNC_CLK_GT_BYPASS_M2CUB_LPSYNC_CLK_GT_BYPASS_SHIFT                                  0
#define PCTRL_M2CUB_LPSYNC_CLK_GT_BYPASS_M2CUB_LPSYNC_CLK_GT_BYPASS_MASK                                   0x00000001
#define PCTRL_SYSCUB_LPSYNC_CLK_GT_BYPASS                  0x31a0
#define PCTRL_SYSCUB_LPSYNC_CLK_GT_BYPASS_SYSCUB_LPSYNC_CLK_GT_BYPASS_SHIFT                                0
#define PCTRL_SYSCUB_LPSYNC_CLK_GT_BYPASS_SYSCUB_LPSYNC_CLK_GT_BYPASS_MASK                                 0x00000001
#define PCTRL_CPUCUB_LPSYNC_CLK_GT_BYPASS                  0x31a4
#define PCTRL_CPUCUB_LPSYNC_CLK_GT_BYPASS_CPUCUB_LPSYNC_CLK_GT_BYPASS_SHIFT                                0
#define PCTRL_CPUCUB_LPSYNC_CLK_GT_BYPASS_CPUCUB_LPSYNC_CLK_GT_BYPASS_MASK                                 0x00000001
#define PCTRL_SYSMEM01_LPSYNC_CLK_GT_BYPASS                0x31a8
#define PCTRL_SYSMEM01_LPSYNC_CLK_GT_BYPASS_SYSMEM01_LPSYNC_CLK_GT_BYPASS_SHIFT                            0
#define PCTRL_SYSMEM01_LPSYNC_CLK_GT_BYPASS_SYSMEM01_LPSYNC_CLK_GT_BYPASS_MASK                             0x00000001
#define PCTRL_SYSMEM23_LPSYNC_CLK_GT_BYPASS                0x31ac
#define PCTRL_SYSMEM23_LPSYNC_CLK_GT_BYPASS_SYSMEM23_LPSYNC_CLK_GT_BYPASS_SHIFT                            0
#define PCTRL_SYSMEM23_LPSYNC_CLK_GT_BYPASS_SYSMEM23_LPSYNC_CLK_GT_BYPASS_MASK                             0x00000001
#define PCTRL_UB_USA_TMO_EN                                0x31b0
#define PCTRL_UB_USA_TMO_EN_UB_USA_TMO_EN_SHIFT                                                            0
#define PCTRL_UB_USA_TMO_EN_UB_USA_TMO_EN_MASK                                                             0x00000001
#define PCTRL_UB_CHECKBIT_SYSCUB_TOP                       0x31b4
#define PCTRL_UB_CHECKBIT_SYSCUB_TOP_UB_CHECKBIT_SYSCUB_TOP_SHIFT                                          0
#define PCTRL_UB_CHECKBIT_SYSCUB_TOP_UB_CHECKBIT_SYSCUB_TOP_MASK                                           0x0000ffff
#define PCTRL_UB_CHECKBIT_SYSMEM                           0x31b8
#define PCTRL_UB_CHECKBIT_SYSMEM_UB_CHECKBIT_SYSMEM_SHIFT                                                  0
#define PCTRL_UB_CHECKBIT_SYSMEM_UB_CHECKBIT_SYSMEM_MASK                                                   0x0000ffff
#define PCTRL_PERI_MEM_CTRL_BUS_LOW                        0x3280
#define PCTRL_PERI_MEM_CTRL_BUS_MID                        0x3284
#define PCTRL_PERI_MEM_CTRL_BUS_HIGH                       0x3288
#define PCTRL_DDR_PWRL_CTRL_CHA                            0x3300
#define PCTRL_DDR_PWRL_CTRL_CHA_BROADCAST2DDR_ADB400_PWRQ_PERMIT_DENY_SAR_CHA_SHIFT                        0
#define PCTRL_DDR_PWRL_CTRL_CHA_BROADCAST2DDR_ADB400_PWRQ_PERMIT_DENY_SAR_CHA_MASK                         0x00000001
#define PCTRL_DDR_PWRL_CTRL_CHA_BROADCAST2DDR_ADB400_PWRQRENS_CHA_SHIFT                                    4
#define PCTRL_DDR_PWRL_CTRL_CHA_BROADCAST2DDR_ADB400_PWRQRENS_CHA_MASK                                     0x00000010
#define PCTRL_DDR_PWRL_CTRL_CHB                            0x3304
#define PCTRL_DDR_PWRL_CTRL_CHB_BROADCAST2DDR_ADB400_PWRQ_PERMIT_DENY_SAR_CHB_SHIFT                        0
#define PCTRL_DDR_PWRL_CTRL_CHB_BROADCAST2DDR_ADB400_PWRQ_PERMIT_DENY_SAR_CHB_MASK                         0x00000001
#define PCTRL_DDR_PWRL_CTRL_CHB_BROADCAST2DDR_ADB400_PWRQRENS_CHB_SHIFT                                    4
#define PCTRL_DDR_PWRL_CTRL_CHB_BROADCAST2DDR_ADB400_PWRQRENS_CHB_MASK                                     0x00000010
#define PCTRL_DDR_PWRL_CTRL_CHC                            0x3308
#define PCTRL_DDR_PWRL_CTRL_CHC_BROADCAST2DDR_ADB400_PWRQ_PERMIT_DENY_SAR_CHC_SHIFT                        0
#define PCTRL_DDR_PWRL_CTRL_CHC_BROADCAST2DDR_ADB400_PWRQ_PERMIT_DENY_SAR_CHC_MASK                         0x00000001
#define PCTRL_DDR_PWRL_CTRL_CHC_BROADCAST2DDR_ADB400_PWRQRENS_CHC_SHIFT                                    4
#define PCTRL_DDR_PWRL_CTRL_CHC_BROADCAST2DDR_ADB400_PWRQRENS_CHC_MASK                                     0x00000010
#define PCTRL_DDR_PWRL_CTRL_CHD                            0x330c
#define PCTRL_DDR_PWRL_CTRL_CHD_BROADCAST2DDR_ADB400_PWRQ_PERMIT_DENY_SAR_CHD_SHIFT                        0
#define PCTRL_DDR_PWRL_CTRL_CHD_BROADCAST2DDR_ADB400_PWRQ_PERMIT_DENY_SAR_CHD_MASK                         0x00000001
#define PCTRL_DDR_PWRL_CTRL_CHD_BROADCAST2DDR_ADB400_PWRQRENS_CHD_SHIFT                                    4
#define PCTRL_DDR_PWRL_CTRL_CHD_BROADCAST2DDR_ADB400_PWRQRENS_CHD_MASK                                     0x00000010
#define PCTRL_DDR_STATUS_CHA                               0x3310
#define PCTRL_DDR_STATUS_CHA_BROADCAST2DDR_ADB400_PWRQACCEPTNS_CHA_SHIFT                                   0
#define PCTRL_DDR_STATUS_CHA_BROADCAST2DDR_ADB400_PWRQACCEPTNS_CHA_MASK                                    0x00000001
#define PCTRL_DDR_STATUS_CHA_BROADCAST2DDR_ADB400_PWRQDENYS_CHA_SHIFT                                      1
#define PCTRL_DDR_STATUS_CHA_BROADCAST2DDR_ADB400_PWRQDENYS_CHA_MASK                                       0x00000002
#define PCTRL_DDR_STATUS_CHA_BROADCAST2DDR_ADB400_PWRQACTIVES_CHA_SHIFT                                    2
#define PCTRL_DDR_STATUS_CHA_BROADCAST2DDR_ADB400_PWRQACTIVES_CHA_MASK                                     0x00000004
#define PCTRL_DDR_STATUS_CHB                               0x3314
#define PCTRL_DDR_STATUS_CHB_BROADCAST2DDR_ADB400_PWRQACCEPTNS_CHB_SHIFT                                   0
#define PCTRL_DDR_STATUS_CHB_BROADCAST2DDR_ADB400_PWRQACCEPTNS_CHB_MASK                                    0x00000001
#define PCTRL_DDR_STATUS_CHB_BROADCAST2DDR_ADB400_PWRQDENYS_CHB_SHIFT                                      1
#define PCTRL_DDR_STATUS_CHB_BROADCAST2DDR_ADB400_PWRQDENYS_CHB_MASK                                       0x00000002
#define PCTRL_DDR_STATUS_CHB_BROADCAST2DDR_ADB400_PWRQACTIVES_CHB_SHIFT                                    2
#define PCTRL_DDR_STATUS_CHB_BROADCAST2DDR_ADB400_PWRQACTIVES_CHB_MASK                                     0x00000004
#define PCTRL_DDR_STATUS_CHC                               0x3318
#define PCTRL_DDR_STATUS_CHC_BROADCAST2DDR_ADB400_PWRQACCEPTNS_CHC_SHIFT                                   0
#define PCTRL_DDR_STATUS_CHC_BROADCAST2DDR_ADB400_PWRQACCEPTNS_CHC_MASK                                    0x00000001
#define PCTRL_DDR_STATUS_CHC_BROADCAST2DDR_ADB400_PWRQDENYS_CHC_SHIFT                                      1
#define PCTRL_DDR_STATUS_CHC_BROADCAST2DDR_ADB400_PWRQDENYS_CHC_MASK                                       0x00000002
#define PCTRL_DDR_STATUS_CHC_BROADCAST2DDR_ADB400_PWRQACTIVES_CHC_SHIFT                                    2
#define PCTRL_DDR_STATUS_CHC_BROADCAST2DDR_ADB400_PWRQACTIVES_CHC_MASK                                     0x00000004
#define PCTRL_DDR_STATUS_CHD                               0x331c
#define PCTRL_DDR_STATUS_CHD_BROADCAST2DDR_ADB400_PWRQACCEPTNS_CHD_SHIFT                                   0
#define PCTRL_DDR_STATUS_CHD_BROADCAST2DDR_ADB400_PWRQACCEPTNS_CHD_MASK                                    0x00000001
#define PCTRL_DDR_STATUS_CHD_BROADCAST2DDR_ADB400_PWRQDENYS_CHD_SHIFT                                      1
#define PCTRL_DDR_STATUS_CHD_BROADCAST2DDR_ADB400_PWRQDENYS_CHD_MASK                                       0x00000002
#define PCTRL_DDR_STATUS_CHD_BROADCAST2DDR_ADB400_PWRQACTIVES_CHD_SHIFT                                    2
#define PCTRL_DDR_STATUS_CHD_BROADCAST2DDR_ADB400_PWRQACTIVES_CHD_MASK                                     0x00000004
#define PCTRL_DDR_HWFFC_STATUS                             0x3320
#define PCTRL_DDR_HWFFC_STATUS_DDR_HWFFC_ACK_STEP0_CHA_SHIFT                                               0
#define PCTRL_DDR_HWFFC_STATUS_DDR_HWFFC_ACK_STEP0_CHA_MASK                                                0x00000001
#define PCTRL_DDR_HWFFC_STATUS_DDR_HWFFC_ACK_STEP0_CHB_SHIFT                                               1
#define PCTRL_DDR_HWFFC_STATUS_DDR_HWFFC_ACK_STEP0_CHB_MASK                                                0x00000002
#define PCTRL_DDR_HWFFC_STATUS_DDR_HWFFC_ACK_STEP0_CHC_SHIFT                                               2
#define PCTRL_DDR_HWFFC_STATUS_DDR_HWFFC_ACK_STEP0_CHC_MASK                                                0x00000004
#define PCTRL_DDR_HWFFC_STATUS_DDR_HWFFC_ACK_STEP0_CHD_SHIFT                                               3
#define PCTRL_DDR_HWFFC_STATUS_DDR_HWFFC_ACK_STEP0_CHD_MASK                                                0x00000008
#define PCTRL_DDR_HWFFC_STATUS_DDR_HWFFC_ACK_STEP1_CHA_SHIFT                                               4
#define PCTRL_DDR_HWFFC_STATUS_DDR_HWFFC_ACK_STEP1_CHA_MASK                                                0x00000010
#define PCTRL_DDR_HWFFC_STATUS_DDR_HWFFC_ACK_STEP1_CHB_SHIFT                                               5
#define PCTRL_DDR_HWFFC_STATUS_DDR_HWFFC_ACK_STEP1_CHB_MASK                                                0x00000020
#define PCTRL_DDR_HWFFC_STATUS_DDR_HWFFC_ACK_STEP1_CHC_SHIFT                                               6
#define PCTRL_DDR_HWFFC_STATUS_DDR_HWFFC_ACK_STEP1_CHC_MASK                                                0x00000040
#define PCTRL_DDR_HWFFC_STATUS_DDR_HWFFC_ACK_STEP1_CHD_SHIFT                                               7
#define PCTRL_DDR_HWFFC_STATUS_DDR_HWFFC_ACK_STEP1_CHD_MASK                                                0x00000080
#define PCTRL_DDR_CDB_PWR_CTRL_CHA                         0x3324
#define PCTRL_DDR_CDB_PWR_CTRL_CHA_DDR_SYS_CDB_SLV_PWR_REQ_CHA_SHIFT                                       0
#define PCTRL_DDR_CDB_PWR_CTRL_CHA_DDR_SYS_CDB_SLV_PWR_REQ_CHA_MASK                                        0x00000001
#define PCTRL_DDR_CDB_PWR_CTRL_CHB                         0x3328
#define PCTRL_DDR_CDB_PWR_CTRL_CHB_DDR_SYS_CDB_SLV_PWR_REQ_CHB_SHIFT                                       0
#define PCTRL_DDR_CDB_PWR_CTRL_CHB_DDR_SYS_CDB_SLV_PWR_REQ_CHB_MASK                                        0x00000001
#define PCTRL_DDR_CDB_PWR_CTRL_CHC                         0x332c
#define PCTRL_DDR_CDB_PWR_CTRL_CHC_DDR_SYS_CDB_SLV_PWR_REQ_CHC_SHIFT                                       0
#define PCTRL_DDR_CDB_PWR_CTRL_CHC_DDR_SYS_CDB_SLV_PWR_REQ_CHC_MASK                                        0x00000001
#define PCTRL_DDR_CDB_PWR_CTRL_CHD                         0x3330
#define PCTRL_DDR_CDB_PWR_CTRL_CHD_DDR_SYS_CDB_SLV_PWR_REQ_CHD_SHIFT                                       0
#define PCTRL_DDR_CDB_PWR_CTRL_CHD_DDR_SYS_CDB_SLV_PWR_REQ_CHD_MASK                                        0x00000001
#define PCTRL_DDR_CDB_PWR_STATUS_CHA                       0x3334
#define PCTRL_DDR_CDB_PWR_STATUS_CHA_DDR_SYS_CDB_SLV_PWR_ACK_CHA_SHIFT                                     0
#define PCTRL_DDR_CDB_PWR_STATUS_CHA_DDR_SYS_CDB_SLV_PWR_ACK_CHA_MASK                                      0x00000001
#define PCTRL_DDR_CDB_PWR_STATUS_CHB                       0x3338
#define PCTRL_DDR_CDB_PWR_STATUS_CHB_DDR_SYS_CDB_SLV_PWR_ACK_CHB_SHIFT                                     0
#define PCTRL_DDR_CDB_PWR_STATUS_CHB_DDR_SYS_CDB_SLV_PWR_ACK_CHB_MASK                                      0x00000001
#define PCTRL_DDR_CDB_PWR_STATUS_CHC                       0x333c
#define PCTRL_DDR_CDB_PWR_STATUS_CHC_DDR_SYS_CDB_SLV_PWR_ACK_CHC_SHIFT                                     0
#define PCTRL_DDR_CDB_PWR_STATUS_CHC_DDR_SYS_CDB_SLV_PWR_ACK_CHC_MASK                                      0x00000001
#define PCTRL_DDR_CDB_PWR_STATUS_CHD                       0x3340
#define PCTRL_DDR_CDB_PWR_STATUS_CHD_DDR_SYS_CDB_SLV_PWR_ACK_CHD_SHIFT                                     0
#define PCTRL_DDR_CDB_PWR_STATUS_CHD_DDR_SYS_CDB_SLV_PWR_ACK_CHD_MASK                                      0x00000001
#define PCTRL_TPC_ADDR_MASK0                               0x3800
#define PCTRL_TPC_ADDR_MASK1                               0x3804
#define PCTRL_TPC_SCAR_EN                                  0x3808
#define PCTRL_TPC_SCAR_EN_TPC_SCAR_EN_SHIFT                                                                0
#define PCTRL_TPC_SCAR_EN_TPC_SCAR_EN_MASK                                                                 0x00000001
#define PCTRL_NPU_SUBCHIP_PWR_SYS_ACK_PCTRL                0x380c
#define PCTRL_NPU_SUBCHIP_PWR_SYS_ACK_PCTRL_NPU_SUBCHIP_PWR_SYS_ACK_PCTRL_SHIFT                            0
#define PCTRL_NPU_SUBCHIP_PWR_SYS_ACK_PCTRL_NPU_SUBCHIP_PWR_SYS_ACK_PCTRL_MASK                             0x00000001
#define PCTRL_NPU_SUBCHIP_PWR_SYS_REQ_PCTRL                0x3810
#define PCTRL_NPU_SUBCHIP_PWR_SYS_REQ_PCTRL_NPU_SUBCHIP_PWR_SYS_REQ_PCTRL_SHIFT                            0
#define PCTRL_NPU_SUBCHIP_PWR_SYS_REQ_PCTRL_NPU_SUBCHIP_PWR_SYS_REQ_PCTRL_MASK                             0x00000001
#define PCTRL_NPU_SUBSYS_PWR_SYS_ACK_PCTRL                 0x3814
#define PCTRL_NPU_SUBSYS_PWR_SYS_ACK_PCTRL_NPU_SUBSYS_PWR_SYS_ACK_PCTRL_SHIFT                              0
#define PCTRL_NPU_SUBSYS_PWR_SYS_ACK_PCTRL_NPU_SUBSYS_PWR_SYS_ACK_PCTRL_MASK                               0x00000001
#define PCTRL_NPU_SUBSYS_PWR_SYS_REQ_PCTRL                 0x3818
#define PCTRL_NPU_SUBSYS_PWR_SYS_REQ_PCTRL_NPU_SUBSYS_PWR_SYS_REQ_PCTRL_SHIFT                              0
#define PCTRL_NPU_SUBSYS_PWR_SYS_REQ_PCTRL_NPU_SUBSYS_PWR_SYS_REQ_PCTRL_MASK                               0x00000001
#define PCTRL_NPU_PAXC_TMO_EN_PCTRL                        0x381c
#define PCTRL_NPU_PAXC_TMO_EN_PCTRL_NPU_PAXC_TMO_EN_PCTRL_SHIFT                                            0
#define PCTRL_NPU_PAXC_TMO_EN_PCTRL_NPU_PAXC_TMO_EN_PCTRL_MASK                                             0x00000001
#define PCTRL_PERI_TIMER_NS_INTR_MASK                      0x3a00
#define PCTRL_PERI_TIMER_NS_INTR_MASK_PERI_TIMER_NS_INTR_MASK_SHIFT                                        0
#define PCTRL_PERI_TIMER_NS_INTR_MASK_PERI_TIMER_NS_INTR_MASK_MASK                                         0x000000ff
#define PCTRL_PERI_TIMER_S_INTR_MASK                       0x3a04
#define PCTRL_PERI_TIMER_S_INTR_MASK_PERI_TIMER_S_INTR_MASK_SHIFT                                          0
#define PCTRL_PERI_TIMER_S_INTR_MASK_PERI_TIMER_S_INTR_MASK_MASK                                           0x000000ff
#define PCTRL_PERI_WDT_NS_INTR_MASK                        0x3a08
#define PCTRL_PERI_WDT_NS_INTR_MASK_PERI_WDT_NS_INTR_MASK_SHIFT                                            0
#define PCTRL_PERI_WDT_NS_INTR_MASK_PERI_WDT_NS_INTR_MASK_MASK                                             0x00000003
#define PCTRL_PERI_WDT_S_INTR_MASK                         0x3a0c
#define PCTRL_PERI_WDT_S_INTR_MASK_PERI_WDT_S_INTR_MASK_SHIFT                                              0
#define PCTRL_PERI_WDT_S_INTR_MASK_PERI_WDT_S_INTR_MASK_MASK                                               0x00000003
#define PCTRL_PERI_UART_NS_INTR_MASK                       0x3a10
#define PCTRL_PERI_UART_NS_INTR_MASK_PERI_UART_NS_INTR_MASK_SHIFT                                          0
#define PCTRL_PERI_UART_NS_INTR_MASK_PERI_UART_NS_INTR_MASK_MASK                                           0x0000000f
#define PCTRL_IPC0_S_INTR_MASK_L                           0x3a14
#define PCTRL_IPC0_S_INTR_MASK_L_IPC0_S_INTR_MASK_L_SHIFT                                                  0
#define PCTRL_IPC0_S_INTR_MASK_L_IPC0_S_INTR_MASK_L_MASK                                                   0x0000ffff
#define PCTRL_IPC0_S_INTR_MASK_H                           0x3a18
#define PCTRL_IPC0_S_INTR_MASK_H_IPC0_S_INTR_MASK_H_SHIFT                                                  0
#define PCTRL_IPC0_S_INTR_MASK_H_IPC0_S_INTR_MASK_H_MASK                                                   0x0000ffff
#define PCTRL_IPC1_NS_INTR_MASK_L                          0x3a1c
#define PCTRL_IPC1_NS_INTR_MASK_L_IPC1_NS_INTR_MASK_L_SHIFT                                                0
#define PCTRL_IPC1_NS_INTR_MASK_L_IPC1_NS_INTR_MASK_L_MASK                                                 0x0000ffff
#define PCTRL_IPC1_NS_INTR_MASK_H                          0x3a20
#define PCTRL_IPC1_NS_INTR_MASK_H_IPC1_NS_INTR_MASK_H_SHIFT                                                0
#define PCTRL_IPC1_NS_INTR_MASK_H_IPC1_NS_INTR_MASK_H_MASK                                                 0x0000ffff
#define PCTRL_IPC2_NS_INTR_MASK_L                          0x3a24
#define PCTRL_IPC2_NS_INTR_MASK_L_IPC2_NS_INTR_MASK_L_SHIFT                                                0
#define PCTRL_IPC2_NS_INTR_MASK_L_IPC2_NS_INTR_MASK_L_MASK                                                 0x0000ffff
#define PCTRL_IPC2_NS_INTR_MASK_H                          0x3a28
#define PCTRL_IPC2_NS_INTR_MASK_H_IPC2_NS_INTR_MASK_H_SHIFT                                                0
#define PCTRL_IPC2_NS_INTR_MASK_H_IPC2_NS_INTR_MASK_H_MASK                                                 0x0000ffff
#define PCTRL_IPC3_NS_INTR_MASK_L                          0x3a2c
#define PCTRL_IPC3_NS_INTR_MASK_L_IPC3_NS_INTR_MASK_L_SHIFT                                                0
#define PCTRL_IPC3_NS_INTR_MASK_L_IPC3_NS_INTR_MASK_L_MASK                                                 0x0000ffff
#define PCTRL_IPC3_NS_INTR_MASK_H                          0x3a30
#define PCTRL_IPC3_NS_INTR_MASK_H_IPC3_NS_INTR_MASK_H_SHIFT                                                0
#define PCTRL_IPC3_NS_INTR_MASK_H_IPC3_NS_INTR_MASK_H_MASK                                                 0x0000ffff
#define PCTRL_UB_LOCK                                      0x3c00
#define PCTRL_UB_LOCK_DMC_INTLV_MODE_LOCK_SHIFT                                                            0
#define PCTRL_UB_LOCK_DMC_INTLV_MODE_LOCK_MASK                                                             0x00000001
#define PCTRL_UB_LOCK_UB_AA_ADDR_SCRB_SEL_LOCK_SHIFT                                                       1
#define PCTRL_UB_LOCK_UB_AA_ADDR_SCRB_SEL_LOCK_MASK                                                        0x00000002
#define PCTRL_UB_LOCK_UB_DDR_TYPE_LOCK_SHIFT                                                               2
#define PCTRL_UB_LOCK_UB_DDR_TYPE_LOCK_MASK                                                                0x00000004
#define PCTRL_UB_LOCK_UB_PHMA_EN_LOCK_SHIFT                                                                3
#define PCTRL_UB_LOCK_UB_PHMA_EN_LOCK_MASK                                                                 0x00000008
#define PCTRL_UB_LOCK_UB_SUBCHN_BIT_ID_LOCK_SHIFT                                                          4
#define PCTRL_UB_LOCK_UB_SUBCHN_BIT_ID_LOCK_MASK                                                           0x00000010
#define PCTRL_UB_LOCK_UB_PHMA_SPACE_LOCK_SHIFT                                                             5
#define PCTRL_UB_LOCK_UB_PHMA_SPACE_LOCK_MASK                                                              0x00000020
#define PCTRL_UB_LOCK_UB_DDR_SPACE_LOCK_SHIFT                                                              6
#define PCTRL_UB_LOCK_UB_DDR_SPACE_LOCK_MASK                                                               0x00000040
#define PCTRL_UB_LOCK_UB_SUBCHN_ADDR_MASK_L_LOCK_SHIFT                                                     7
#define PCTRL_UB_LOCK_UB_SUBCHN_ADDR_MASK_L_LOCK_MASK                                                      0x00000080
#define PCTRL_UB_LOCK_UB_SUBCHN_ADDR_MASK_H_LOCK_SHIFT                                                     8
#define PCTRL_UB_LOCK_UB_SUBCHN_ADDR_MASK_H_LOCK_MASK                                                      0x00000100
#define PCTRL_UB_LOCK_UB_SUBCHN_SCRB_EN_LOCK_SHIFT                                                         9
#define PCTRL_UB_LOCK_UB_SUBCHN_SCRB_EN_LOCK_MASK                                                          0x00000200
#define PCTRL_SCE_COMM_NS_SID0                             0x4000
#define PCTRL_SCE_COMM_NS_SID0_SCE_COMM_NS_SID0_SHIFT                                                      0
#define PCTRL_SCE_COMM_NS_SID0_SCE_COMM_NS_SID0_MASK                                                       0x000000ff
#define PCTRL_SCE_COMM_NS_SID1                             0x4004
#define PCTRL_SCE_COMM_NS_SID1_SCE_COMM_NS_SID1_SHIFT                                                      0
#define PCTRL_SCE_COMM_NS_SID1_SCE_COMM_NS_SID1_MASK                                                       0x000000ff
#define PCTRL_XRCP_NS_SID0                                 0x4008
#define PCTRL_XRCP_NS_SID0_XRCP_NS_SID0_SHIFT                                                              0
#define PCTRL_XRCP_NS_SID0_XRCP_NS_SID0_MASK                                                               0x000000ff
#define PCTRL_PERFCTRL_NS_SID0                             0x400c
#define PCTRL_PERFCTRL_NS_SID0_PERFCTRL_NS_SID0_SHIFT                                                      0
#define PCTRL_PERFCTRL_NS_SID0_PERFCTRL_NS_SID0_MASK                                                       0x000000ff
#define PCTRL_PMHUB_NS_SID                                 0x4010
#define PCTRL_PMHUB_NS_SID_PMHUB_NS_SID_SHIFT                                                              0
#define PCTRL_PMHUB_NS_SID_PMHUB_NS_SID_MASK                                                               0x000000ff
#define PCTRL_SCE_SEC_NS_SID0                              0x4014
#define PCTRL_SCE_SEC_NS_SID0_SCE_SEC_NS_SID0_SHIFT                                                        0
#define PCTRL_SCE_SEC_NS_SID0_SCE_SEC_NS_SID0_MASK                                                         0x000000ff
#define PCTRL_SCE_COMM_S_SID0                              0x6000
#define PCTRL_SCE_COMM_S_SID0_SCE_COMM_S_SID0_SHIFT                                                        0
#define PCTRL_SCE_COMM_S_SID0_SCE_COMM_S_SID0_MASK                                                         0x000000ff
#define PCTRL_SCE_SEC_S_SID0                               0x6004
#define PCTRL_SCE_SEC_S_SID0_SCE_SEC_S_SID0_SHIFT                                                          0
#define PCTRL_SCE_SEC_S_SID0_SCE_SEC_S_SID0_MASK                                                           0x000000ff
#define PCTRL_PMHUB_S_SID                                  0x6008
#define PCTRL_PMHUB_S_SID_PMHUB_S_SID_SHIFT                                                                0
#define PCTRL_PMHUB_S_SID_PMHUB_S_SID_MASK                                                                 0x000000ff
#define PCTRL_SCE_COMM_NS_SSID0                            0x8000
#define PCTRL_SCE_COMM_NS_SSID0_SCE_COMM_NS_SSID0_SHIFT                                                    0
#define PCTRL_SCE_COMM_NS_SSID0_SCE_COMM_NS_SSID0_MASK                                                     0x000000ff
#define PCTRL_SCE_COMM_NS_SSID1                            0x8004
#define PCTRL_SCE_COMM_NS_SSID1_SCE_COMM_NS_SSID1_SHIFT                                                    0
#define PCTRL_SCE_COMM_NS_SSID1_SCE_COMM_NS_SSID1_MASK                                                     0x000000ff
#define PCTRL_SCE_COMM_NS_SSIDV0                           0x8008
#define PCTRL_SCE_COMM_NS_SSIDV0_SCE_COMM_NS_SSIDV0_SHIFT                                                  0
#define PCTRL_SCE_COMM_NS_SSIDV0_SCE_COMM_NS_SSIDV0_MASK                                                   0x00000001
#define PCTRL_SCE_COMM_NS_SSIDV1                           0x800c
#define PCTRL_SCE_COMM_NS_SSIDV1_SCE_COMM_NS_SSIDV1_SHIFT                                                  0
#define PCTRL_SCE_COMM_NS_SSIDV1_SCE_COMM_NS_SSIDV1_MASK                                                   0x00000001
#define PCTRL_XRCP_NS_SSID0                                0x8010
#define PCTRL_XRCP_NS_SSID0_XRCP_NS_SSID0_SHIFT                                                            0
#define PCTRL_XRCP_NS_SSID0_XRCP_NS_SSID0_MASK                                                             0x000000ff
#define PCTRL_XRCP_NS_SSIDV0                               0x8014
#define PCTRL_XRCP_NS_SSIDV0_XRCP_NS_SSIDV0_SHIFT                                                          0
#define PCTRL_XRCP_NS_SSIDV0_XRCP_NS_SSIDV0_MASK                                                           0x00000001
#define PCTRL_PMHUB_NS_SSID                                0x8018
#define PCTRL_PMHUB_NS_SSID_PMHUB_NS_SSID_SHIFT                                                            0
#define PCTRL_PMHUB_NS_SSID_PMHUB_NS_SSID_MASK                                                             0x000000ff
#define PCTRL_PMHUB_NS_SSIDV                               0x801c
#define PCTRL_PMHUB_NS_SSIDV_PMHUB_NS_SSIDV_SHIFT                                                          0
#define PCTRL_PMHUB_NS_SSIDV_PMHUB_NS_SSIDV_MASK                                                           0x00000001
#define PCTRL_PERFCTRL_NS_SSID0                            0x8020
#define PCTRL_PERFCTRL_NS_SSID0_PERFCTRL_NS_SSID0_SHIFT                                                    0
#define PCTRL_PERFCTRL_NS_SSID0_PERFCTRL_NS_SSID0_MASK                                                     0x000000ff
#define PCTRL_PERFCTRL_NS_SSIDV                            0x8024
#define PCTRL_PERFCTRL_NS_SSIDV_PERFCTRL_NS_SSIDV_SHIFT                                                    0
#define PCTRL_PERFCTRL_NS_SSIDV_PERFCTRL_NS_SSIDV_MASK                                                     0x00000001
#define PCTRL_SCE_SEC_NS_SSID0                             0x8028
#define PCTRL_SCE_SEC_NS_SSID0_SCE_SEC_NS_SSID0_SHIFT                                                      0
#define PCTRL_SCE_SEC_NS_SSID0_SCE_SEC_NS_SSID0_MASK                                                       0x000000ff
#define PCTRL_SCE_SEC_NS_SSIDV0                            0x802c
#define PCTRL_SCE_SEC_NS_SSIDV0_SCE_SEC_NS_SSIDV0_SHIFT                                                    0
#define PCTRL_SCE_SEC_NS_SSIDV0_SCE_SEC_NS_SSIDV0_MASK                                                     0x00000001
#define PCTRL_SCE_COMM_S_SSID0                             0xa000
#define PCTRL_SCE_COMM_S_SSID0_SCE_COMM_S_SSID0_SHIFT                                                      0
#define PCTRL_SCE_COMM_S_SSID0_SCE_COMM_S_SSID0_MASK                                                       0x000000ff
#define PCTRL_SCE_COMM_S_SSIDV0                            0xa004
#define PCTRL_SCE_COMM_S_SSIDV0_SCE_COMM_S_SSIDV0_SHIFT                                                    0
#define PCTRL_SCE_COMM_S_SSIDV0_SCE_COMM_S_SSIDV0_MASK                                                     0x00000001
#define PCTRL_PERI_DMA1_SSID                               0xa008
#define PCTRL_PERI_DMA1_SSID_PERI_DMA1_SSID_SHIFT                                                          0
#define PCTRL_PERI_DMA1_SSID_PERI_DMA1_SSID_MASK                                                           0x000000ff
#define PCTRL_PERI_DMA0_SSID                               0xa00c
#define PCTRL_PERI_DMA0_SSID_PERI_DMA0_SSID_SHIFT                                                          0
#define PCTRL_PERI_DMA0_SSID_PERI_DMA0_SSID_MASK                                                           0x000000ff
#define PCTRL_PERI_DMA1_SSIDV                              0xa010
#define PCTRL_PERI_DMA1_SSIDV_PERI_DMA1_SSIDV_SHIFT                                                        0
#define PCTRL_PERI_DMA1_SSIDV_PERI_DMA1_SSIDV_MASK                                                         0x00000001
#define PCTRL_PERI_DMA0_SSIDV                              0xa014
#define PCTRL_PERI_DMA0_SSIDV_PERI_DMA0_SSIDV_SHIFT                                                        0
#define PCTRL_PERI_DMA0_SSIDV_PERI_DMA0_SSIDV_MASK                                                         0x00000001
#define PCTRL_SCE_SEC_S_SSID0                              0xa018
#define PCTRL_SCE_SEC_S_SSID0_SCE_SEC_S_SSID0_SHIFT                                                        0
#define PCTRL_SCE_SEC_S_SSID0_SCE_SEC_S_SSID0_MASK                                                         0x000000ff
#define PCTRL_SCE_SEC_S_SSIDV0                             0xa01c
#define PCTRL_SCE_SEC_S_SSIDV0_SCE_SEC_S_SSIDV0_SHIFT                                                      0
#define PCTRL_SCE_SEC_S_SSIDV0_SCE_SEC_S_SSIDV0_MASK                                                       0x00000001
#define PCTRL_PMHUB_S_SSID                                 0xa020
#define PCTRL_PMHUB_S_SSID_PMHUB_S_SSID_SHIFT                                                              0
#define PCTRL_PMHUB_S_SSID_PMHUB_S_SSID_MASK                                                               0x000000ff
#define PCTRL_PMHUB_S_SSIDV                                0xa024
#define PCTRL_PMHUB_S_SSIDV_PMHUB_S_SSIDV_SHIFT                                                            0
#define PCTRL_PMHUB_S_SSIDV_PMHUB_S_SSIDV_MASK                                                             0x00000001
#define PCTRL_DV_VERIFY                                    0xbffc

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} pctrl_version_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int timer_ns_en :  8;
        unsigned int reserved_0  : 24;
    } reg;
} pctrl_timer_ns_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_timer_ns_1_pause :  1;
        unsigned int peri_timer_ns_2_pause :  1;
        unsigned int peri_timer_ns_3_pause :  1;
        unsigned int peri_timer_ns_4_pause :  1;
        unsigned int reserved_0            : 12;
        unsigned int _bm_                  : 16;
    } reg;
} pctrl_timer_ns_pause_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_wdt0_pause :  1;
        unsigned int peri_wdt1_pause :  1;
        unsigned int reserved_0      : 14;
        unsigned int _bm_            : 16;
    } reg;
} pctrl_wdt_ns_pause_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_dma0_lp_debug_0 : 32;
    } reg;
} pctrl_peri_dma0_lp_debug_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_dma0_lp_debug_1 : 32;
    } reg;
} pctrl_peri_dma0_lp_debug_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_dma0_lp_debug_2 : 32;
    } reg;
} pctrl_peri_dma0_lp_debug_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_dma0_lp_debug_3 : 32;
    } reg;
} pctrl_peri_dma0_lp_debug_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_dma0_lp_debug_4 : 32;
    } reg;
} pctrl_peri_dma0_lp_debug_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_dma0_lp_debug_5 : 32;
    } reg;
} pctrl_peri_dma0_lp_debug_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_dma0_lp_debug_6 : 32;
    } reg;
} pctrl_peri_dma0_lp_debug_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_dma0_lp_debug_7 : 32;
    } reg;
} pctrl_peri_dma0_lp_debug_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_dma0_lp_debug_8 : 32;
    } reg;
} pctrl_peri_dma0_lp_debug_8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_dma1_lp_debug_0 : 32;
    } reg;
} pctrl_peri_dma1_lp_debug_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_dma1_lp_debug_1 : 32;
    } reg;
} pctrl_peri_dma1_lp_debug_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_dma1_lp_debug_2 : 32;
    } reg;
} pctrl_peri_dma1_lp_debug_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_dma1_lp_debug_3 : 32;
    } reg;
} pctrl_peri_dma1_lp_debug_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_dma1_lp_debug_4 : 32;
    } reg;
} pctrl_peri_dma1_lp_debug_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_dma1_lp_debug_5 : 32;
    } reg;
} pctrl_peri_dma1_lp_debug_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_dma1_lp_debug_6 : 32;
    } reg;
} pctrl_peri_dma1_lp_debug_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_dma1_lp_debug_7 : 32;
    } reg;
} pctrl_peri_dma1_lp_debug_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_dma1_lp_debug8 :  6;
        unsigned int reserved_0          : 26;
    } reg;
} pctrl_peri_dma1_lp_debug_8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_dma0_debug_ch_num_i :  5;
        unsigned int reserved_0               : 27;
    } reg;
} pctrl_peri_dma0_debug_ch_num_i_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_dma1_debug_ch_num_i :  5;
        unsigned int reserved_0               : 27;
    } reg;
} pctrl_peri_dma1_debug_ch_num_i_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int idle_flag_perfstat_tcubist :  1;
        unsigned int reserved_0                 : 31;
    } reg;
} pctrl_idle_flag_perfstat_tcubist_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int idle_flag_perfstat_xrcp :  1;
        unsigned int reserved_0              : 31;
    } reg;
} pctrl_idle_flag_perfstat_xrcp_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int idle_flag_perfstat_cpu :  1;
        unsigned int reserved_0             : 31;
    } reg;
} pctrl_idle_flag_perfstat_cpu_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_timer_ns_raw_intr_st :  8;
        unsigned int reserved_0                : 24;
    } reg;
} pctrl_peri_timer_ns_raw_intr_st_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_timer_s_raw_intr_st :  8;
        unsigned int reserved_0               : 24;
    } reg;
} pctrl_peri_timer_s_raw_intr_st_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_timer_ns_mask_intr_st :  8;
        unsigned int reserved_0                 : 24;
    } reg;
} pctrl_peri_timer_ns_mask_intr_st_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_timer_s_mask_intr_st :  8;
        unsigned int reserved_0                : 24;
    } reg;
} pctrl_peri_timer_s_mask_intr_st_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_wdt_ns_raw_intr_st :  2;
        unsigned int reserved_0              : 30;
    } reg;
} pctrl_peri_wdt_ns_raw_intr_st_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_wdt_ns_mask_intr_st :  2;
        unsigned int reserved_0               : 30;
    } reg;
} pctrl_peri_wdt_ns_mask_intr_st_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_wdt_s_raw_intr_st :  2;
        unsigned int reserved_0             : 30;
    } reg;
} pctrl_peri_wdt_s_raw_intr_st_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_wdt_s_mask_intr_st :  2;
        unsigned int reserved_0              : 30;
    } reg;
} pctrl_peri_wdt_s_mask_intr_st_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_uart_ns_raw_intr_st :  4;
        unsigned int reserved_0               : 28;
    } reg;
} pctrl_peri_uart_ns_raw_intr_st_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_uart_ns_mask_intr_st :  4;
        unsigned int reserved_0                : 28;
    } reg;
} pctrl_peri_uart_ns_mask_intr_st_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipc0_s_raw_intr_st : 32;
    } reg;
} pctrl_ipc0_s_raw_intr_st_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipc0_s_mask_intr_st : 32;
    } reg;
} pctrl_ipc0_s_mask_intr_st_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipc1_ns_raw_intr_st : 32;
    } reg;
} pctrl_ipc1_ns_raw_intr_st_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipc1_ns_mask_intr_st : 32;
    } reg;
} pctrl_ipc1_ns_mask_intr_st_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipc2_ns_raw_intr_st : 32;
    } reg;
} pctrl_ipc2_ns_raw_intr_st_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipc2_ns_mask_intr_st : 32;
    } reg;
} pctrl_ipc2_ns_mask_intr_st_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipc3_ns_raw_intr_st : 32;
    } reg;
} pctrl_ipc3_ns_raw_intr_st_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipc3_ns_mask_intr_st : 32;
    } reg;
} pctrl_ipc3_ns_mask_intr_st_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int paxc0_gpu_cub_no_pending :  1;
        unsigned int reserved_0               : 31;
    } reg;
} pctrl_paxc0_gpu_cub_no_pending_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int paxc1_gpu_cub_no_pending :  1;
        unsigned int reserved_0               : 31;
    } reg;
} pctrl_paxc1_gpu_cub_no_pending_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int paxc2_gpu_cub_no_pending :  1;
        unsigned int reserved_0               : 31;
    } reg;
} pctrl_paxc2_gpu_cub_no_pending_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int paxc3_gpu_cub_no_pending :  1;
        unsigned int reserved_0               : 31;
    } reg;
} pctrl_paxc3_gpu_cub_no_pending_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int paxc_tcu_gpu_cub_no_pending :  1;
        unsigned int reserved_0                  : 31;
    } reg;
} pctrl_paxc_tcu_gpu_cub_no_pending_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int paxc0_disp_cub_no_pending :  1;
        unsigned int reserved_0                : 31;
    } reg;
} pctrl_paxc0_disp_cub_no_pending_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int paxc1_disp_cub_no_pending :  1;
        unsigned int reserved_0                : 31;
    } reg;
} pctrl_paxc1_disp_cub_no_pending_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int paxc_m1ub_no_pending :  1;
        unsigned int reserved_0           : 31;
    } reg;
} pctrl_paxc_m1ub_no_pending_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int paxc0_m2ub_no_pending :  1;
        unsigned int reserved_0            : 31;
    } reg;
} pctrl_paxc0_m2ub_no_pending_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int paxc1_m2ub_no_pending :  1;
        unsigned int reserved_0            : 31;
    } reg;
} pctrl_paxc1_m2ub_no_pending_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int paxc_syscub_top_no_pending :  1;
        unsigned int reserved_0                 : 31;
    } reg;
} pctrl_paxc_syscub_top_no_pending_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int npucub_paxc_no_pending :  1;
        unsigned int reserved_0             : 31;
    } reg;
} pctrl_npucub_paxc_no_pending_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int usa_rd_nopending_0 :  1;
        unsigned int reserved_0         : 31;
    } reg;
} pctrl_usa_rd_nopending_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int usa_rd_nopending_1 :  1;
        unsigned int reserved_0         : 31;
    } reg;
} pctrl_usa_rd_nopending_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int usa_rd_nopending_2 :  1;
        unsigned int reserved_0         : 31;
    } reg;
} pctrl_usa_rd_nopending_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int usa_rd_nopending_3 :  1;
        unsigned int reserved_0         : 31;
    } reg;
} pctrl_usa_rd_nopending_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int usa_wr_nopending_0 :  1;
        unsigned int reserved_0         : 31;
    } reg;
} pctrl_usa_wr_nopending_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int usa_wr_nopending_1 :  1;
        unsigned int reserved_0         : 31;
    } reg;
} pctrl_usa_wr_nopending_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int usa_wr_nopending_2 :  1;
        unsigned int reserved_0         : 31;
    } reg;
} pctrl_usa_wr_nopending_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int usa_wr_nopending_3 :  1;
        unsigned int reserved_0         : 31;
    } reg;
} pctrl_usa_wr_nopending_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipc0_gt_bypass :  1;
        unsigned int ipc1_gt_bypass :  1;
        unsigned int ipc2_gt_bypass :  1;
        unsigned int ipc3_gt_bypass :  1;
        unsigned int reserved_0     : 12;
        unsigned int _bm_           : 16;
    } reg;
} pctrl_ipc_gt_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uart0_debug : 32;
    } reg;
} pctrl_uart0_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uart1_debug : 32;
    } reg;
} pctrl_uart1_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uart2_debug : 32;
    } reg;
} pctrl_uart2_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uart3_debug : 32;
    } reg;
} pctrl_uart3_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uart4_debug : 32;
    } reg;
} pctrl_uart4_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uart5_debug : 32;
    } reg;
} pctrl_uart5_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uart6_debug : 32;
    } reg;
} pctrl_uart6_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uart7_debug : 32;
    } reg;
} pctrl_uart7_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uart15_debug : 32;
    } reg;
} pctrl_uart15_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i2c0_debug : 22;
        unsigned int reserved_0 : 10;
    } reg;
} pctrl_i2c0_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i2c1_debug : 22;
        unsigned int reserved_0 : 10;
    } reg;
} pctrl_i2c1_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i2c2_debug : 22;
        unsigned int reserved_0 : 10;
    } reg;
} pctrl_i2c2_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i2c3_debug : 22;
        unsigned int reserved_0 : 10;
    } reg;
} pctrl_i2c3_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i2c4_debug : 22;
        unsigned int reserved_0 : 10;
    } reg;
} pctrl_i2c4_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i2c5_debug : 22;
        unsigned int reserved_0 : 10;
    } reg;
} pctrl_i2c5_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i2c6_debug : 22;
        unsigned int reserved_0 : 10;
    } reg;
} pctrl_i2c6_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i2c7_debug : 22;
        unsigned int reserved_0 : 10;
    } reg;
} pctrl_i2c7_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i2c8_debug : 22;
        unsigned int reserved_0 : 10;
    } reg;
} pctrl_i2c8_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i2c9_debug : 22;
        unsigned int reserved_0 : 10;
    } reg;
} pctrl_i2c9_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i2c10_debug : 22;
        unsigned int reserved_0  : 10;
    } reg;
} pctrl_i2c10_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i2c11_debug : 22;
        unsigned int reserved_0  : 10;
    } reg;
} pctrl_i2c11_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i2c12_debug : 22;
        unsigned int reserved_0  : 10;
    } reg;
} pctrl_i2c12_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i2c13_debug : 22;
        unsigned int reserved_0  : 10;
    } reg;
} pctrl_i2c13_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i2c14_debug : 22;
        unsigned int reserved_0  : 10;
    } reg;
} pctrl_i2c14_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i2c15_debug : 22;
        unsigned int reserved_0  : 10;
    } reg;
} pctrl_i2c15_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i2c16_debug : 22;
        unsigned int reserved_0  : 10;
    } reg;
} pctrl_i2c16_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i2c17_debug : 22;
        unsigned int reserved_0  : 10;
    } reg;
} pctrl_i2c17_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i2c18_debug : 22;
        unsigned int reserved_0  : 10;
    } reg;
} pctrl_i2c18_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int i2c19_debug : 22;
        unsigned int reserved_0  : 10;
    } reg;
} pctrl_i2c19_debug_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_arprot_config :  2;
        unsigned int reserved_0         : 30;
    } reg;
} pctrl_xrcp_arprot_config_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_awprot_config :  2;
        unsigned int reserved_0         : 30;
    } reg;
} pctrl_xrcp_awprot_config_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_arqos :  3;
        unsigned int reserved_0 : 29;
    } reg;
} pctrl_xrcp_arqos_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_awqos :  3;
        unsigned int reserved_0 : 29;
    } reg;
} pctrl_xrcp_awqos_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int perf_gate_bypass :  1;
        unsigned int reserved_0       : 31;
    } reg;
} pctrl_perf_gate_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int perfctrl_awqos :  3;
        unsigned int reserved_0     : 29;
    } reg;
} pctrl_perfctrl_awqos_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int qos_ctrl_w_satcom :  3;
        unsigned int reserved_0        : 29;
    } reg;
} pctrl_qos_ctrl_w_satcom_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int qos_ctrl_r_satcom :  3;
        unsigned int reserved_0        : 29;
    } reg;
} pctrl_qos_ctrl_r_satcom_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int bbip_idle_status :  1;
        unsigned int reserved_0       : 31;
    } reg;
} pctrl_bbip_idle_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ptp_1pps_satcom_mask :  1;
        unsigned int reserved_0           : 31;
    } reg;
} pctrl_ptp_1pps_satcom_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_cfgcmo_event_syn :  1;
        unsigned int reserved_0           : 31;
    } reg;
} pctrl_uha_cfgcmo_event_syn_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_data_ret_wg0_lp_en :  1;
        unsigned int uha_data_wg1_lp_en     :  1;
        unsigned int uha_data_wg2_lp_en     :  1;
        unsigned int uha_data_wg3_lp_en     :  1;
        unsigned int uha_tag_ret_lp_en      :  1;
        unsigned int reserved_0             : 11;
        unsigned int _bm_                   : 16;
    } reg;
} pctrl_uha_hw_lp_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_ras_timeout_enable_i :  1;
        unsigned int reserved_0               : 31;
    } reg;
} pctrl_uha_ras_timeout_enable_i_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha0_ras_timeout_status_o :  1;
        unsigned int reserved_0                : 31;
    } reg;
} pctrl_uha0_ras_timeout_status_o_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha1_ras_timeout_status_o :  1;
        unsigned int reserved_0                : 31;
    } reg;
} pctrl_uha1_ras_timeout_status_o_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha2_ras_timeout_status_o :  1;
        unsigned int reserved_0                : 31;
    } reg;
} pctrl_uha2_ras_timeout_status_o_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha3_ras_timeout_status_o :  1;
        unsigned int reserved_0                : 31;
    } reg;
} pctrl_uha3_ras_timeout_status_o_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int perf_stat_lp_cfg :  1;
        unsigned int reserved_0       : 31;
    } reg;
} pctrl_perf_stat_lp_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_xctrl_ddr_0_mask_en :  1;
        unsigned int intr_to_xctrl_ddr_1_mask_en :  1;
        unsigned int reserved_0                  : 14;
        unsigned int _bm_                        : 16;
    } reg;
} pctrl_intr_to_xctrl_ddr_mask_en_ns_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_xctrl_ddr_0_mask_status :  1;
        unsigned int intr_to_xctrl_ddr_1_mask_status :  1;
        unsigned int reserved_0                      : 30;
    } reg;
} pctrl_intr_to_xctrl_ddr_mask_st_ns_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_xctrl_ddr_0_raw_status :  1;
        unsigned int intr_to_xctrl_ddr_1_raw_status :  1;
        unsigned int reserved_0                     : 30;
    } reg;
} pctrl_intr_to_xctrl_ddr_raw_st_ns_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_acpu_112_mask_en :  1;
        unsigned int intr_to_acpu_134_mask_en :  1;
        unsigned int intr_to_acpu_135_mask_en :  1;
        unsigned int intr_to_acpu_113_mask_en :  1;
        unsigned int reserved_0               : 12;
        unsigned int _bm_                     : 16;
    } reg;
} pctrl_intr_to_acpu_mask_en_ns_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_acpu_112_mask_status :  1;
        unsigned int intr_to_acpu_134_mask_status :  1;
        unsigned int intr_to_acpu_135_mask_status :  1;
        unsigned int intr_to_acpu_113_mask_status :  1;
        unsigned int reserved_0                   : 28;
    } reg;
} pctrl_intr_to_acpu_mask_st_ns_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_acpu_112_raw_status :  1;
        unsigned int intr_to_acpu_134_raw_status :  1;
        unsigned int intr_to_acpu_135_raw_status :  1;
        unsigned int intr_to_acpu_113_raw_status :  1;
        unsigned int reserved_0                  : 28;
    } reg;
} pctrl_intr_to_acpu_raw_st_ns_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_acpu_500_mask_en :  4;
        unsigned int reserved_0                     : 12;
        unsigned int _bm_                           : 16;
    } reg;
} pctrl_intr_merge_to_acpu_500_mask_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_acpu_500_mask_status :  4;
        unsigned int reserved_0                         : 28;
    } reg;
} pctrl_intr_merge_to_acpu_500_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_acpu_500_raw_status :  4;
        unsigned int reserved_0                        : 28;
    } reg;
} pctrl_intr_merge_to_acpu_500_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_acpu_501_mask_en :  4;
        unsigned int reserved_0                     : 12;
        unsigned int _bm_                           : 16;
    } reg;
} pctrl_intr_merge_to_acpu_501_mask_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_acpu_501_mask_status :  4;
        unsigned int reserved_0                         : 28;
    } reg;
} pctrl_intr_merge_to_acpu_501_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_acpu_501_raw_status :  4;
        unsigned int reserved_0                        : 28;
    } reg;
} pctrl_intr_merge_to_acpu_501_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_acpu_502_mask_en_l : 16;
        unsigned int _bm_                             : 16;
    } reg;
} pctrl_intr_merge_to_acpu_502_mask_en_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_acpu_502_mask_en_h :  7;
        unsigned int reserved_0                       :  9;
        unsigned int _bm_                             : 16;
    } reg;
} pctrl_intr_merge_to_acpu_502_mask_en_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_acpu_502_raw_status : 23;
        unsigned int reserved_0                        :  9;
    } reg;
} pctrl_intr_merge_to_acpu_502_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_acpu_502_mask_status : 23;
        unsigned int reserved_0                         :  9;
    } reg;
} pctrl_intr_merge_to_acpu_502_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_acpu_504_mask_en :  7;
        unsigned int reserved_0                     :  9;
        unsigned int _bm_                           : 16;
    } reg;
} pctrl_intr_merge_to_acpu_504_mask_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_acpu_504_mask_status :  7;
        unsigned int reserved_0                         : 25;
    } reg;
} pctrl_intr_merge_to_acpu_504_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_acpu_504_raw_status :  7;
        unsigned int reserved_0                        : 25;
    } reg;
} pctrl_intr_merge_to_acpu_504_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_xctrl_cpu_104_mask_en :  3;
        unsigned int reserved_0                          : 13;
        unsigned int _bm_                                : 16;
    } reg;
} pctrl_intr_merge_to_xctrl_cpu_104_mask_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_xctrl_cpu_104_mask_status :  3;
        unsigned int reserved_0                              : 29;
    } reg;
} pctrl_intr_merge_to_xctrl_cpu_104_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_xctrl_cpu_104_raw_status :  3;
        unsigned int reserved_0                             : 29;
    } reg;
} pctrl_intr_merge_to_xctrl_cpu_104_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_xctrl_cpu_237_mask_en :  2;
        unsigned int reserved_0                          : 14;
        unsigned int _bm_                                : 16;
    } reg;
} pctrl_intr_merge_to_xctrl_cpu_237_mask_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_xctrl_cpu_237_mask_status :  2;
        unsigned int reserved_0                              : 30;
    } reg;
} pctrl_intr_merge_to_xctrl_cpu_237_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_xctrl_cpu_237_raw_status :  2;
        unsigned int reserved_0                             : 30;
    } reg;
} pctrl_intr_merge_to_xctrl_cpu_237_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_xctrl_cpu_109_mask_en :  4;
        unsigned int reserved_0                          : 12;
        unsigned int _bm_                                : 16;
    } reg;
} pctrl_intr_merge_to_xctrl_cpu_109_mask_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_xctrl_cpu_109_mask_status :  4;
        unsigned int reserved_0                              : 28;
    } reg;
} pctrl_intr_merge_to_xctrl_cpu_109_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_xctrl_cpu_109_raw_status :  4;
        unsigned int reserved_0                             : 28;
    } reg;
} pctrl_intr_merge_to_xctrl_cpu_109_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_acpu_782_mask_en :  9;
        unsigned int reserved_0                     :  7;
        unsigned int _bm_                           : 16;
    } reg;
} pctrl_intr_merge_to_acpu_782_mask_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_acpu_782_mask_status :  9;
        unsigned int reserved_0                         : 23;
    } reg;
} pctrl_intr_merge_to_acpu_782_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_acpu_782_raw_status :  9;
        unsigned int reserved_0                        : 23;
    } reg;
} pctrl_intr_merge_to_acpu_782_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_acpu_786_mask_en :  6;
        unsigned int reserved_0                     : 10;
        unsigned int _bm_                           : 16;
    } reg;
} pctrl_intr_merge_to_acpu_786_mask_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_acpu_786_raw_status :  6;
        unsigned int reserved_0                        : 26;
    } reg;
} pctrl_intr_merge_to_acpu_786_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_acpu_786_mask_status :  6;
        unsigned int reserved_0                         : 26;
    } reg;
} pctrl_intr_merge_to_acpu_786_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_acpu_787_mask_en :  4;
        unsigned int reserved_0                     : 12;
        unsigned int _bm_                           : 16;
    } reg;
} pctrl_intr_merge_to_acpu_787_mask_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_acpu_787_raw_status :  4;
        unsigned int reserved_0                        : 28;
    } reg;
} pctrl_intr_merge_to_acpu_787_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_acpu_787_mask_status :  4;
        unsigned int reserved_0                         : 28;
    } reg;
} pctrl_intr_merge_to_acpu_787_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tcu_bist_axi4mux_sel :  1;
        unsigned int reserved_0           : 31;
    } reg;
} pctrl_tcu_bist_axi4mux_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysdata_bist_axi4mux_sel :  1;
        unsigned int reserved_0               : 31;
    } reg;
} pctrl_sysdata_bist_axi4mux_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int broadcast_sysmem_sel :  4;
        unsigned int reserved_0           : 28;
    } reg;
} pctrl_broadcast_sysmem_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int broadcast_mr_pmpu_sel :  4;
        unsigned int reserved_0            : 28;
    } reg;
} pctrl_broadcast_mr_pmpu_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cpu_noc_pdom_sys_idlereq :  1;
        unsigned int reserved_0               : 31;
    } reg;
} pctrl_cpu_noc_pdom_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cpu_noc_pdom_sys_idleack :  1;
        unsigned int cpu_noc_pdom_sys_idle    :  1;
        unsigned int reserved_0               : 30;
    } reg;
} pctrl_cpu_noc_pdom_idle_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrse_noc_timeout_en      :  1;
        unsigned int hss1_noc_timeout_en      :  1;
        unsigned int hss2_noc_timeout_en      :  1;
        unsigned int cpu_noc_timeout_en       :  1;
        unsigned int gpucfg_noc_timeout_en    :  1;
        unsigned int dma_noc_timeout_en       :  1;
        unsigned int sys0_noc_timeout_en      :  1;
        unsigned int sys1_noc_timeout_en      :  1;
        unsigned int sysdata_noc_timeout_en   :  1;
        unsigned int syscfg_noc_timeout_en    :  1;
        unsigned int broadcast_noc_timeout_en :  1;
        unsigned int hss2_sub_noc_timeout_en  :  1;
        unsigned int reserved_0               :  4;
        unsigned int _bm_                     : 16;
    } reg;
} pctrl_noc_timeout_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int npu_noc_timeout_en     :  1;
        unsigned int npucfg_noc_timeout_en  :  1;
        unsigned int dpu_noc_timeout_en     :  1;
        unsigned int media1_noc_timeout_en  :  1;
        unsigned int isp_noc_timeout_en     :  1;
        unsigned int media2_noc_timeout_en  :  1;
        unsigned int isp_mcu_noc_timeout_en :  1;
        unsigned int venc_noc_timeout_en    :  1;
        unsigned int reserved_0             :  8;
        unsigned int _bm_                   : 16;
    } reg;
} pctrl_media_noc_timeout_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss1_dcdr_cfg_timeout    :  1;
        unsigned int hss1_noc_service_timeout :  1;
        unsigned int hss1_sys0_cfg_timeout    :  1;
        unsigned int hss1_sys0_data_timeout   :  1;
        unsigned int hss1_sys0_rt_timeout     :  1;
        unsigned int hss1_usb_cfg_timeout     :  1;
        unsigned int reserved_0               : 26;
    } reg;
} pctrl_hss1_noc_port_timeout_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss2_dcdr_cfg_timeout    :  1;
        unsigned int hss2_noc_service_timeout :  1;
        unsigned int hss2_pcie0_cfg_timeout   :  1;
        unsigned int hss2_pcie1_cfg_timeout   :  1;
        unsigned int hss2_pcie2_cfg_timeout   :  1;
        unsigned int hss2_pcie3_cfg_timeout   :  1;
        unsigned int hss2_sdio_cfg_timeout    :  1;
        unsigned int hss2_sys1_cfg_timeout    :  1;
        unsigned int hss2_sys1_data_timeout   :  1;
        unsigned int hss2_sys1_rt_timeout     :  1;
        unsigned int reserved_0               : 22;
    } reg;
} pctrl_hss2_noc_port_timeout_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss2_dcdrsub_cfg_timeout    :  1;
        unsigned int hss2_pcie4_cfg_timeout      :  1;
        unsigned int hss2sub_noc_service_timeout :  1;
        unsigned int reserved_0                  : 29;
    } reg;
} pctrl_hss2_sub_noc_port_timeout_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrse_dcdr0_timeout       :  1;
        unsigned int xrse_dcdr1_timeout       :  1;
        unsigned int xrse_dcdr2_timeout       :  1;
        unsigned int xrse_e100ub_timeout      :  1;
        unsigned int xrse_e100ace_timeout     :  1;
        unsigned int xrse_lpisao_timeout      :  1;
        unsigned int xrse_noc_service_timeout :  1;
        unsigned int xrse_sys0cfg_timeout     :  1;
        unsigned int xrse_sys0data_timeout    :  1;
        unsigned int reserved_0               : 23;
    } reg;
} pctrl_xrse_noc_port_timeout_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cpu_crg_timeout         :  1;
        unsigned int cpu_giccfg_timeout      :  1;
        unsigned int cpu_m3buscfg_timeout    :  1;
        unsigned int cpu_noc_service_timeout :  1;
        unsigned int cpu_syscfg_timeout      :  1;
        unsigned int cpu_sysdata_timeout     :  1;
        unsigned int cpu_utility_timeout     :  1;
        unsigned int reserved_0              : 25;
    } reg;
} pctrl_cpu_noc_port_timeout_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpu_magni_timeout          :  1;
        unsigned int gpucfg_noc_service_timeout :  1;
        unsigned int gpu_subchip_timeout        :  1;
        unsigned int reserved_0                 : 29;
    } reg;
} pctrl_gpucfg_noc_port_timeout_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int broadcast_ddrcfg_p0_tgt_timeout   :  1;
        unsigned int broadcast_ddrcfg_p1_tgt_timeout   :  1;
        unsigned int broadcast_ddrcfg_p2_tgt_timeout   :  1;
        unsigned int broadcast_ddrcfg_p3_tgt_timeout   :  1;
        unsigned int broadcast_syscub_p0_tgt_timeout   :  1;
        unsigned int broadcast_syscub_p1_tgt_timeout   :  1;
        unsigned int broadcast_syscub_p2_tgt_timeout   :  1;
        unsigned int broadcast_syscub_p3_tgt_timeout   :  1;
        unsigned int broadcast_sysmem_p0_tgt_timeout   :  1;
        unsigned int broadcast_sysmem_p1_tgt_timeout   :  1;
        unsigned int broadcast_sysmem_p2_tgt_timeout   :  1;
        unsigned int broadcast_sysmem_p3_tgt_timeout   :  1;
        unsigned int broadcast_usa_sec_p0_tgt_timeout  :  1;
        unsigned int broadcast_usa_sec_p1_tgt_timeout  :  1;
        unsigned int broadcast_usa_sec_p2_tgt_timeout  :  1;
        unsigned int broadcast_usa_sec_p3_tgt_timeout  :  1;
        unsigned int broadcast_noc_service_tgt_timeout :  1;
        unsigned int broadcast_noc_timeout_reserve0    :  1;
        unsigned int broadcast_noc_timeout_reserve1    :  1;
        unsigned int broadcast_noc_timeout_reserve2    :  1;
        unsigned int broadcast_noc_timeout_reserve3    :  1;
        unsigned int broadcast_noc_timeout_reserve4    :  1;
        unsigned int broadcast_noc_timeout_reserve5    :  1;
        unsigned int broadcast_noc_timeout_reserve6    :  1;
        unsigned int broadcast_noc_timeout_reserve7    :  1;
        unsigned int broadcast_noc_timeout_reserve8    :  1;
        unsigned int broadcast_noc_timeout_reserve9    :  1;
        unsigned int broadcast_noc_timeout_reserve10   :  1;
        unsigned int broadcast_noc_timeout_reserve11   :  1;
        unsigned int broadcast_noc_timeout_reserve12   :  1;
        unsigned int broadcast_noc_timeout_reserve13   :  1;
        unsigned int broadcast_noc_timeout_reserve14   :  1;
    } reg;
} pctrl_broadcast_noc_port_timeout_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dma_peridma_apb4_32_tgt_timeout  :  1;
        unsigned int dma_syscfg_axi4_64_tgt_timeout   :  1;
        unsigned int dma_sysdata_axi4_128_tgt_timeout :  1;
        unsigned int dma_xrcc_apb4_32_tgt_timeout     :  1;
        unsigned int dma_noc_service_tgt_timeout      :  1;
        unsigned int dma_noc_timeout_reserve0         :  1;
        unsigned int dma_noc_timeout_reserve1         :  1;
        unsigned int dma_noc_timeout_reserve2         :  1;
        unsigned int dma_noc_timeout_reserve3         :  1;
        unsigned int dma_noc_timeout_reserve4         :  1;
        unsigned int dma_noc_timeout_reserve5         :  1;
        unsigned int dma_noc_timeout_reserve6         :  1;
        unsigned int dma_noc_timeout_reserve7         :  1;
        unsigned int dma_noc_timeout_reserve8         :  1;
        unsigned int dma_noc_timeout_reserve9         :  1;
        unsigned int dma_noc_timeout_reserve10        :  1;
        unsigned int dma_noc_timeout_reserve11        :  1;
        unsigned int dma_noc_timeout_reserve12        :  1;
        unsigned int dma_noc_timeout_reserve13        :  1;
        unsigned int dma_noc_timeout_reserve14        :  1;
        unsigned int dma_noc_timeout_reserve15        :  1;
        unsigned int dma_noc_timeout_reserve16        :  1;
        unsigned int dma_noc_timeout_reserve17        :  1;
        unsigned int dma_noc_timeout_reserve18        :  1;
        unsigned int dma_noc_timeout_reserve19        :  1;
        unsigned int dma_noc_timeout_reserve20        :  1;
        unsigned int dma_noc_timeout_reserve21        :  1;
        unsigned int dma_noc_timeout_reserve22        :  1;
        unsigned int dma_noc_timeout_reserve23        :  1;
        unsigned int dma_noc_timeout_reserve24        :  1;
        unsigned int dma_noc_timeout_reserve25        :  1;
        unsigned int dma_noc_timeout_reserve26        :  1;
    } reg;
} pctrl_dma_noc_port_timeout_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sys0_dsi_cfg_apb4_32_tgt_timeout   :  1;
        unsigned int sys0_hss1_cfg_nsp_32_tgt_timeout   :  1;
        unsigned int sys0_lpis_cfg_nsp_64_tgt_timeout   :  1;
        unsigned int sys0_noc_service_tgt_timeout       :  1;
        unsigned int sys0_syscfg_nsp_64_tgt_timeout     :  1;
        unsigned int sys0_sysdata_nsp_128_tgt_timeout   :  1;
        unsigned int sys0_sysdata_nsp_64_tgt_timeout    :  1;
        unsigned int sys0_sysdata_rt_nsp_64_tgt_timeout :  1;
        unsigned int sys0_xrse_cfg_nsp_64_tgt_timeout   :  1;
        unsigned int sys0_noc_timeout_reserve0          :  1;
        unsigned int sys0_noc_timeout_reserve1          :  1;
        unsigned int sys0_noc_timeout_reserve2          :  1;
        unsigned int sys0_noc_timeout_reserve3          :  1;
        unsigned int sys0_noc_timeout_reserve4          :  1;
        unsigned int sys0_noc_timeout_reserve5          :  1;
        unsigned int sys0_noc_timeout_reserve6          :  1;
        unsigned int sys0_noc_timeout_reserve7          :  1;
        unsigned int sys0_noc_timeout_reserve8          :  1;
        unsigned int sys0_noc_timeout_reserve9          :  1;
        unsigned int sys0_noc_timeout_reserve10         :  1;
        unsigned int sys0_noc_timeout_reserve11         :  1;
        unsigned int sys0_noc_timeout_reserve12         :  1;
        unsigned int sys0_noc_timeout_reserve13         :  1;
        unsigned int sys0_noc_timeout_reserve14         :  1;
        unsigned int sys0_noc_timeout_reserve15         :  1;
        unsigned int sys0_noc_timeout_reserve16         :  1;
        unsigned int sys0_noc_timeout_reserve17         :  1;
        unsigned int sys0_noc_timeout_reserve18         :  1;
        unsigned int sys0_noc_timeout_reserve19         :  1;
        unsigned int sys0_noc_timeout_reserve20         :  1;
        unsigned int sys0_noc_timeout_reserve21         :  1;
        unsigned int sys0_noc_timeout_reserve22         :  1;
    } reg;
} pctrl_sys0_noc_port_timeout_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sys1_hss2_cfg_nsp_64_tgt_timeout       :  1;
        unsigned int sys1_noc_service_tgt_timeout           :  1;
        unsigned int sys1_satellite_apb4_32_tgt_timeout     :  1;
        unsigned int sys1_syscfg_nsp_64_tgt_timeout         :  1;
        unsigned int sys1_sysdata_nsp_128_tgt_timeout       :  1;
        unsigned int sys1_sysdata_rt_nsp_64_tgt_timeout     :  1;
        unsigned int sys1_satellite_cfg_axi4_64_tgt_timeout :  1;
        unsigned int sys1_noc_timeout_reserve0              :  1;
        unsigned int sys1_noc_timeout_reserve1              :  1;
        unsigned int sys1_noc_timeout_reserve2              :  1;
        unsigned int sys1_noc_timeout_reserve3              :  1;
        unsigned int sys1_noc_timeout_reserve4              :  1;
        unsigned int sys1_noc_timeout_reserve5              :  1;
        unsigned int sys1_noc_timeout_reserve6              :  1;
        unsigned int sys1_noc_timeout_reserve7              :  1;
        unsigned int sys1_noc_timeout_reserve8              :  1;
        unsigned int sys1_noc_timeout_reserve9              :  1;
        unsigned int sys1_noc_timeout_reserve10             :  1;
        unsigned int sys1_noc_timeout_reserve11             :  1;
        unsigned int sys1_noc_timeout_reserve12             :  1;
        unsigned int sys1_noc_timeout_reserve13             :  1;
        unsigned int sys1_noc_timeout_reserve14             :  1;
        unsigned int sys1_noc_timeout_reserve15             :  1;
        unsigned int sys1_noc_timeout_reserve16             :  1;
        unsigned int sys1_noc_timeout_reserve17             :  1;
        unsigned int sys1_noc_timeout_reserve18             :  1;
        unsigned int sys1_noc_timeout_reserve19             :  1;
        unsigned int sys1_noc_timeout_reserve20             :  1;
        unsigned int sys1_noc_timeout_reserve21             :  1;
        unsigned int sys1_noc_timeout_reserve22             :  1;
        unsigned int sys1_noc_timeout_reserve23             :  1;
        unsigned int sys1_noc_timeout_reserve24             :  1;
    } reg;
} pctrl_sys1_noc_port_timeout_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysdata_sysdatatbu_axi4_128_tgt_timeout :  1;
        unsigned int sysdata_sysnub_nrt_axi4_256_tgt_timeout :  1;
        unsigned int sysdata_sysnub_rt_axi4_256_tgt_timeout  :  1;
        unsigned int sysdata_noc_service_tgt_timeout         :  1;
        unsigned int sysdata_noc_timeout_reserve0            :  1;
        unsigned int sysdata_noc_timeout_reserve1            :  1;
        unsigned int sysdata_noc_timeout_reserve2            :  1;
        unsigned int sysdata_noc_timeout_reserve3            :  1;
        unsigned int sysdata_noc_timeout_reserve4            :  1;
        unsigned int sysdata_noc_timeout_reserve5            :  1;
        unsigned int sysdata_noc_timeout_reserve6            :  1;
        unsigned int sysdata_noc_timeout_reserve7            :  1;
        unsigned int sysdata_noc_timeout_reserve8            :  1;
        unsigned int sysdata_noc_timeout_reserve9            :  1;
        unsigned int sysdata_noc_timeout_reserve10           :  1;
        unsigned int sysdata_noc_timeout_reserve11           :  1;
        unsigned int sysdata_noc_timeout_reserve12           :  1;
        unsigned int sysdata_noc_timeout_reserve13           :  1;
        unsigned int sysdata_noc_timeout_reserve14           :  1;
        unsigned int sysdata_noc_timeout_reserve15           :  1;
        unsigned int sysdata_noc_timeout_reserve16           :  1;
        unsigned int sysdata_noc_timeout_reserve17           :  1;
        unsigned int sysdata_noc_timeout_reserve18           :  1;
        unsigned int sysdata_noc_timeout_reserve19           :  1;
        unsigned int sysdata_noc_timeout_reserve20           :  1;
        unsigned int sysdata_noc_timeout_reserve21           :  1;
        unsigned int sysdata_noc_timeout_reserve22           :  1;
        unsigned int sysdata_noc_timeout_reserve23           :  1;
        unsigned int sysdata_noc_timeout_reserve24           :  1;
        unsigned int sysdata_noc_timeout_reserve25           :  1;
        unsigned int sysdata_noc_timeout_reserve26           :  1;
        unsigned int sysdata_noc_timeout_reserve27           :  1;
    } reg;
} pctrl_sysdata_noc_port_timeout_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int syscfg_broadcast_mrpmpu_tgt_timeout :  1;
        unsigned int syscfg_broadcast_uhausa_tgt_timeout :  1;
        unsigned int syscfg_cfgsubsys_tgt_timeout        :  1;
        unsigned int syscfg_cpu_tgt_timeout              :  1;
        unsigned int syscfg_csi_tgt_timeout              :  1;
        unsigned int syscfg_dma_tgt_timeout              :  1;
        unsigned int syscfg_gpu_tgt_timeout              :  1;
        unsigned int syscfg_m1_tgt_timeout               :  1;
        unsigned int syscfg_m2_tgt_timeout               :  1;
        unsigned int syscfg_perimfw_tgt_timeout          :  1;
        unsigned int syscfg_noc_service_tgt_timeout      :  1;
        unsigned int syscfg_npu_tgt_timeout              :  1;
        unsigned int syscfg_peridbg_cfg_tgt_timeout      :  1;
        unsigned int syscfg_perismmu_tgt_timeout         :  1;
        unsigned int syscfg_sys0_tgt_timeout             :  1;
        unsigned int syscfg_sys1_tgt_timeout             :  1;
        unsigned int syscfg_syscub_tgt_timeout           :  1;
        unsigned int syscfg_sysdata_tgt_timeout          :  1;
        unsigned int syscfg_xctrlddr_tgt_timeout         :  1;
        unsigned int syscfg_noc_timeout_reserve0         :  1;
        unsigned int syscfg_noc_timeout_reserve1         :  1;
        unsigned int syscfg_noc_timeout_reserve2         :  1;
        unsigned int syscfg_noc_timeout_reserve3         :  1;
        unsigned int syscfg_noc_timeout_reserve4         :  1;
        unsigned int syscfg_noc_timeout_reserve5         :  1;
        unsigned int syscfg_noc_timeout_reserve6         :  1;
        unsigned int syscfg_noc_timeout_reserve7         :  1;
        unsigned int syscfg_noc_timeout_reserve8         :  1;
        unsigned int syscfg_noc_timeout_reserve9         :  1;
        unsigned int syscfg_noc_timeout_reserve10        :  1;
        unsigned int syscfg_noc_timeout_reserve11        :  1;
        unsigned int syscfg_noc_timeout_reserve12        :  1;
    } reg;
} pctrl_syscfg_noc_port_timeout_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpesm_hss1_no_pending_trans_r       :  1;
        unsigned int dpesm_hss1_no_pending_trans_w       :  1;
        unsigned int sys0_hss1_cfg_no_pending_trans_r    :  1;
        unsigned int sys0_hss1_cfg_no_pending_trans_w    :  1;
        unsigned int ufsctrl_hss1_no_pending_trans_r     :  1;
        unsigned int ufsctrl_hss1_no_pending_trans_w     :  1;
        unsigned int ufsesi_hss1_no_pending_trans_r      :  1;
        unsigned int ufsesi_hss1_no_pending_trans_w      :  1;
        unsigned int usb_hss1_data_no_pending_trans_r    :  1;
        unsigned int usb_hss1_data_no_pending_trans_w    :  1;
        unsigned int hss1_dcdr_no_pending_trans          :  1;
        unsigned int hss1_noc_service_no_pending_trans_r :  1;
        unsigned int hss1_noc_service_no_pending_trans_w :  1;
        unsigned int hss1_sys0_cfg_no_pending_trans      :  1;
        unsigned int hss1_sys0_data_no_pending_trans     :  1;
        unsigned int hss1_sys0_rt_no_pending_trans       :  1;
        unsigned int hss1_usb_cfg_no_pending_trans       :  1;
        unsigned int reserved_0                          : 15;
    } reg;
} pctrl_hss1_noc_port_no_pending_trans_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_hss2_no_pending_trans_r       :  1;
        unsigned int pcie0_hss2_no_pending_trans_w       :  1;
        unsigned int pcie1_hss2_no_pending_trans_r       :  1;
        unsigned int pcie1_hss2_no_pending_trans_w       :  1;
        unsigned int pcie2_hss2_no_pending_trans_r       :  1;
        unsigned int pcie2_hss2_no_pending_trans_w       :  1;
        unsigned int pcie3_hss2_no_pending_trans_r       :  1;
        unsigned int pcie3_hss2_no_pending_trans_w       :  1;
        unsigned int sdio_hss2_data_no_pending_trans_r   :  1;
        unsigned int sdio_hss2_data_no_pending_trans_w   :  1;
        unsigned int sys1_hss2_cfg_no_pending_trans_r    :  1;
        unsigned int sys1_hss2_cfg_no_pending_trans_w    :  1;
        unsigned int tcu_hss2_no_pending_trans_r         :  1;
        unsigned int tcu_hss2_no_pending_trans_w         :  1;
        unsigned int hss2_dcdr_cfg_no_pending_trans      :  1;
        unsigned int hss2_noc_service_no_pending_trans_r :  1;
        unsigned int hss2_noc_service_no_pending_trans_w :  1;
        unsigned int hss2_pcie0_cfg_no_pending_trans     :  1;
        unsigned int hss2_pcie1_cfg_no_pending_trans     :  1;
        unsigned int hss2_pcie2_cfg_no_pending_trans     :  1;
        unsigned int hss2_pcie3_cfg_no_pending_trans     :  1;
        unsigned int hss2_sdio_cfg_no_pending_trans      :  1;
        unsigned int hss2_sys1_cfg_no_pending_trans      :  1;
        unsigned int hss2_sys1_data_no_pending_trans     :  1;
        unsigned int hss2_sys1_rt_no_pending_trans       :  1;
        unsigned int reserved_0                          :  7;
    } reg;
} pctrl_hss2_noc_port_no_pending_trans_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie4_hss2_no_pending_trans_r          :  1;
        unsigned int pcie4_hss2_no_pending_trans_w          :  1;
        unsigned int xgmac_hss2_no_pending_trans_r          :  1;
        unsigned int xgmac_hss2_no_pending_trans_w          :  1;
        unsigned int hss2_dcdrsub_cfg_no_pending_trans      :  1;
        unsigned int hss2sub_noc_service_no_pending_trans_r :  1;
        unsigned int hss2sub_noc_service_no_pending_trans_w :  1;
        unsigned int hss2_pcie4_cfg_no_pending_trans        :  1;
        unsigned int reserved_0                             : 24;
    } reg;
} pctrl_hss2_sub_noc_port_no_pending_trans_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int debug_xrse_no_pending_trans_r       :  1;
        unsigned int debug_xrse_no_pending_trans_w       :  1;
        unsigned int dma_xrse_no_pending_trans_r         :  1;
        unsigned int dma_xrse_no_pending_trans_w         :  1;
        unsigned int e100llpp_xrse_no_pending_trans_r    :  1;
        unsigned int e100llpp_xrse_no_pending_trans_w    :  1;
        unsigned int e100mm_xrse_no_pending_trans_r      :  1;
        unsigned int e100mm_xrse_no_pending_trans_w      :  1;
        unsigned int km_xrse_no_pending_trans_r          :  1;
        unsigned int km_xrse_no_pending_trans_w          :  1;
        unsigned int sce_xrse_no_pending_trans_r         :  1;
        unsigned int sce_xrse_no_pending_trans_w         :  1;
        unsigned int sys0cfg_xrse_no_pending_trans_r     :  1;
        unsigned int sys0cfg_xrse_no_pending_trans_w     :  1;
        unsigned int xrse_dcdr0_no_pending_trans         :  1;
        unsigned int xrse_dcdr1_no_pending_trans         :  1;
        unsigned int xrse_dcdr2_no_pending_trans         :  1;
        unsigned int xrse_e100ub_no_pending_trans        :  1;
        unsigned int xrse_e100ace_no_pending_trans       :  1;
        unsigned int xrse_lpisao_no_pending_trans        :  1;
        unsigned int xrse_noc_service_no_pending_trans_r :  1;
        unsigned int xrse_noc_service_no_pending_trans_w :  1;
        unsigned int xrse_sys0cfg_no_pending_trans       :  1;
        unsigned int xrse_sys0data_no_pending_trans      :  1;
        unsigned int reserved_0                          :  8;
    } reg;
} pctrl_xrse_noc_port_no_pending_trans_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int deoc_cpu_no_pending_trans_r        :  1;
        unsigned int deoc_cpu_no_pending_trans_w        :  1;
        unsigned int gicdata_cpu_no_pending_trans_r     :  1;
        unsigned int gicdata_cpu_no_pending_trans_w     :  1;
        unsigned int m3buscfg_cpu_no_pending_trans_r    :  1;
        unsigned int m3buscfg_cpu_no_pending_trans_w    :  1;
        unsigned int m3busdata_cpu_no_pending_trans_r   :  1;
        unsigned int m3busdata_cpu_no_pending_trans_w   :  1;
        unsigned int pp_cpu_no_pending_trans_r          :  1;
        unsigned int pp_cpu_no_pending_trans_w          :  1;
        unsigned int syscfg_cpu_no_pending_trans_r      :  1;
        unsigned int syscfg_cpu_no_pending_trans_w      :  1;
        unsigned int cpu_crg_no_pending_trans           :  1;
        unsigned int cpu_giccfg_no_pending_trans        :  1;
        unsigned int cpu_m3buscfg_no_pending_trans      :  1;
        unsigned int cpu_noc_service_no_pending_trans_r :  1;
        unsigned int cpu_noc_service_no_pending_trans_w :  1;
        unsigned int cpu_syscfg_no_pending_trans        :  1;
        unsigned int cpu_sysdata_no_pending_trans       :  1;
        unsigned int cpu_utility_no_pending_trans       :  1;
        unsigned int reserved_0                         : 12;
    } reg;
} pctrl_cpu_noc_port_no_pending_trans_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int deoc_gpu_no_pending_trans_r           :  1;
        unsigned int deoc_gpu_no_pending_trans_w           :  1;
        unsigned int syscfg_gpu_no_pending_trans_r         :  1;
        unsigned int syscfg_gpu_no_pending_trans_w         :  1;
        unsigned int gpu_magni_no_pending_trans            :  1;
        unsigned int gpucfg_noc_service_no_pending_trans_r :  1;
        unsigned int gpucfg_noc_service_no_pending_trans_w :  1;
        unsigned int gpu_subchip_no_pending_trans          :  1;
        unsigned int reserved_0                            : 24;
    } reg;
} pctrl_gpucfg_noc_port_no_pending_trans_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int broadcast_ddrcfg_p0_tgt_no_pending_trans            :  1;
        unsigned int broadcast_ddrcfg_p1_tgt_no_pending_trans            :  1;
        unsigned int broadcast_ddrcfg_p2_tgt_no_pending_trans            :  1;
        unsigned int broadcast_ddrcfg_p3_tgt_no_pending_trans            :  1;
        unsigned int broadcast_syscub_p0_tgt_no_pending_trans            :  1;
        unsigned int broadcast_syscub_p1_tgt_no_pending_trans            :  1;
        unsigned int broadcast_syscub_p2_tgt_no_pending_trans            :  1;
        unsigned int broadcast_syscub_p3_tgt_no_pending_trans            :  1;
        unsigned int broadcast_sysmem_p0_tgt_no_pending_trans            :  1;
        unsigned int broadcast_sysmem_p1_tgt_no_pending_trans            :  1;
        unsigned int broadcast_sysmem_p2_tgt_no_pending_trans            :  1;
        unsigned int broadcast_sysmem_p3_tgt_no_pending_trans            :  1;
        unsigned int broadcast_usa_sec_p0_tgt_no_pending_trans           :  1;
        unsigned int broadcast_usa_sec_p1_tgt_no_pending_trans           :  1;
        unsigned int broadcast_usa_sec_p2_tgt_no_pending_trans           :  1;
        unsigned int broadcast_usa_sec_p3_tgt_no_pending_trans           :  1;
        unsigned int djtag_broadcast_apb4_32_rd_no_pending_trans         :  1;
        unsigned int djtag_broadcast_apb4_32_wr_no_pending_trans         :  1;
        unsigned int lpis_broadcast_nsp_32_rd_no_pending_trans           :  1;
        unsigned int lpis_broadcast_nsp_32_wr_no_pending_trans           :  1;
        unsigned int syscfg_broadcast_mrpmpu_apb4_32_rd_no_pending_trans :  1;
        unsigned int syscfg_broadcast_mrpmpu_apb4_32_wr_no_pending_trans :  1;
        unsigned int syscfg_broadcast_uhausa_apb4_32_rd_no_pending_trans :  1;
        unsigned int syscfg_broadcast_uhausa_apb4_32_wr_no_pending_trans :  1;
        unsigned int xctrlddr_broadcast_ahblite_32_rd_no_pending_trans   :  1;
        unsigned int xctrlddr_broadcast_ahblite_32_wr_no_pending_trans   :  1;
        unsigned int broadcast_noc_service_rd_no_pending_trans           :  1;
        unsigned int broadcast_noc_service_wr_no_pending_trans           :  1;
        unsigned int internal_broadcast_ddrcfg_tgt_no_pending_trans      :  1;
        unsigned int internal_broadcast_syscub_tgt_no_pending_trans      :  1;
        unsigned int internal_broadcast_sysmem_tgt_no_pending_trans      :  1;
        unsigned int broadcast_no_pending_trans_reserve0                 :  1;
    } reg;
} pctrl_broadcast_noc_port_no_pending_trans_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dcc_dma_axi4_64_rd_no_pending_trans       :  1;
        unsigned int dcc_dma_axi4_64_wr_no_pending_trans       :  1;
        unsigned int dma0_dma_axi4_64_rd_no_pending_trans      :  1;
        unsigned int dma0_dma_axi4_64_wr_no_pending_trans      :  1;
        unsigned int dma1_dma_axi4_64_rd_no_pending_trans      :  1;
        unsigned int dma1_dma_axi4_64_wr_no_pending_trans      :  1;
        unsigned int perf_dma_axi4_128_rd_no_pending_trans     :  1;
        unsigned int perf_dma_axi4_128_wr_no_pending_trans     :  1;
        unsigned int scecomm_dma_axi4_64_rd_no_pending_trans   :  1;
        unsigned int scecomm_dma_axi4_64_wr_no_pending_trans   :  1;
        unsigned int scesec_dma_axi4_64_rd_no_pending_trans    :  1;
        unsigned int scesec_dma_axi4_64_wr_no_pending_trans    :  1;
        unsigned int spi1dma_dma_axi4_32_rd_no_pending_trans   :  1;
        unsigned int spi1dma_dma_axi4_32_wr_no_pending_trans   :  1;
        unsigned int syscfg_dma_nsp_32_rd_no_pending_trans     :  1;
        unsigned int syscfg_dma_nsp_32_wr_no_pending_trans     :  1;
        unsigned int xrcp_dma_axi4_128_rd_no_pending_trans     :  1;
        unsigned int xrcp_dma_axi4_128_wr_no_pending_trans     :  1;
        unsigned int dma_peridma_apb4_32_tgt_no_pending_trans  :  1;
        unsigned int dma_syscfg_axi4_64_tgt_no_pending_trans   :  1;
        unsigned int dma_sysdata_axi4_128_tgt_no_pending_trans :  1;
        unsigned int dma_xrcc_apb4_32_tgt_no_pending_trans     :  1;
        unsigned int dma_noc_service_rd_no_pending_trans       :  1;
        unsigned int dma_noc_service_wr_no_pending_trans       :  1;
        unsigned int dma_noc_no_pending_trans_reserve0         :  1;
        unsigned int dma_noc_no_pending_trans_reserve1         :  1;
        unsigned int dma_noc_no_pending_trans_reserve2         :  1;
        unsigned int dma_noc_no_pending_trans_reserve3         :  1;
        unsigned int dma_noc_no_pending_trans_reserve4         :  1;
        unsigned int dma_noc_no_pending_trans_reserve5         :  1;
        unsigned int dma_noc_no_pending_trans_reserve6         :  1;
        unsigned int dma_noc_no_pending_trans_reserve7         :  1;
    } reg;
} pctrl_dma_noc_port_no_pending_trans_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss1_sys0_cfg_nsp_64_rd_no_pending_trans    :  1;
        unsigned int hss1_sys0_cfg_nsp_64_wr_no_pending_trans    :  1;
        unsigned int hss1_sys0_data_nsp_128_rd_no_pending_trans  :  1;
        unsigned int hss1_sys0_data_nsp_128_wr_no_pending_trans  :  1;
        unsigned int hss1_sys0_rt_nsp_64_rd_no_pending_trans     :  1;
        unsigned int hss1_sys0_rt_nsp_64_wr_no_pending_trans     :  1;
        unsigned int lpis_sys0_cfg_nsp_64_rd_no_pending_trans    :  1;
        unsigned int lpis_sys0_cfg_nsp_64_wr_no_pending_trans    :  1;
        unsigned int lpis_sys0_data_nsp_64_rd_no_pending_trans   :  1;
        unsigned int lpis_sys0_data_nsp_64_wr_no_pending_trans   :  1;
        unsigned int lpis_sys0_rt_nsp_64_rd_no_pending_trans     :  1;
        unsigned int lpis_sys0_rt_nsp_64_wr_no_pending_trans     :  1;
        unsigned int syscfg_sys0_nsp_64_rd_no_pending_trans      :  1;
        unsigned int syscfg_sys0_nsp_64_wr_no_pending_trans      :  1;
        unsigned int xrse_sys0_cfg_nsp_32_rd_no_pending_trans    :  1;
        unsigned int xrse_sys0_cfg_nsp_32_wr_no_pending_trans    :  1;
        unsigned int xrse_sys0_data_nsp_64_rd_no_pending_trans   :  1;
        unsigned int xrse_sys0_data_nsp_64_wr_no_pending_trans   :  1;
        unsigned int sys0_syscfg_nsp_64_tgt_no_pending_trans     :  1;
        unsigned int sys0_sysdata_nsp_128_tgt_no_pending_trans   :  1;
        unsigned int sys0_sysdata_nsp_64_tgt_no_pending_trans    :  1;
        unsigned int sys0_sysdata_rt_nsp_64_tgt_no_pending_trans :  1;
        unsigned int sys0_xrse_cfg_nsp_64_tgt_no_pending_trans   :  1;
        unsigned int sys0_dsi_cfg_apb4_32_tgt_no_pending_trans   :  1;
        unsigned int sys0_hss1_cfg_nsp_32_tgt_no_pending_trans   :  1;
        unsigned int sys0_lpis_cfg_nsp_64_tgt_no_pending_trans   :  1;
        unsigned int sys0_noc_service_rd_no_pending_trans        :  1;
        unsigned int sys0_noc_service_wr_no_pending_trans        :  1;
        unsigned int sys0_noc_no_pending_trans_reserve0          :  1;
        unsigned int sys0_noc_no_pending_trans_reserve1          :  1;
        unsigned int sys0_noc_no_pending_trans_reserve2          :  1;
        unsigned int sys0_noc_no_pending_trans_reserve3          :  1;
    } reg;
} pctrl_sys0_noc_port_no_pending_trans_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss2_sys1_cfg_nsp_32_rd_no_pending_trans    :  1;
        unsigned int hss2_sys1_cfg_nsp_32_wr_no_pending_trans    :  1;
        unsigned int hss2_sys1_data_nsp_128_rd_no_pending_trans  :  1;
        unsigned int hss2_sys1_data_nsp_128_wr_no_pending_trans  :  1;
        unsigned int hss2_sys1_rt_nsp_64_rd_no_pending_trans     :  1;
        unsigned int hss2_sys1_rt_nsp_64_wr_no_pending_trans     :  1;
        unsigned int satellite_sys1_axi4_64_rd_no_pending_trans  :  1;
        unsigned int satellite_sys1_axi4_64_wr_no_pending_trans  :  1;
        unsigned int syscfg_sys1_nsp_32_rd_no_pending_trans      :  1;
        unsigned int syscfg_sys1_nsp_32_wr_no_pending_trans      :  1;
        unsigned int sys1_hss2_cfg_nsp_64_tgt_no_pending_trans   :  1;
        unsigned int sys1_satellite_apb4_32_tgt_no_pending_trans :  1;
        unsigned int sys1_syscfg_nsp_64_tgt_no_pending_trans     :  1;
        unsigned int sys1_sysdata_nsp_128_tgt_no_pending_trans   :  1;
        unsigned int sys1_sysdata_rt_nsp_64_tgt_no_pending_trans :  1;
        unsigned int sys1_noc_service_rd_no_pending_trans        :  1;
        unsigned int sys1_noc_service_wr_no_pending_trans        :  1;
        unsigned int sys1_noc_no_pending_trans_reserve0          :  1;
        unsigned int sys1_noc_no_pending_trans_reserve1          :  1;
        unsigned int sys1_noc_no_pending_trans_reserve2          :  1;
        unsigned int sys1_noc_no_pending_trans_reserve3          :  1;
        unsigned int sys1_noc_no_pending_trans_reserve4          :  1;
        unsigned int sys1_noc_no_pending_trans_reserve5          :  1;
        unsigned int sys1_noc_no_pending_trans_reserve6          :  1;
        unsigned int sys1_noc_no_pending_trans_reserve7          :  1;
        unsigned int sys1_noc_no_pending_trans_reserve8          :  1;
        unsigned int sys1_noc_no_pending_trans_reserve9          :  1;
        unsigned int sys1_noc_no_pending_trans_reserve10         :  1;
        unsigned int sys1_noc_no_pending_trans_reserve11         :  1;
        unsigned int sys1_noc_no_pending_trans_reserve12         :  1;
        unsigned int sys1_noc_no_pending_trans_reserve13         :  1;
        unsigned int sys1_noc_no_pending_trans_reserve14         :  1;
    } reg;
} pctrl_sys1_noc_port_no_pending_trans_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cpu_sysdata_axi4_64_rd_no_pending_trans           :  1;
        unsigned int cpu_sysdata_axi4_64_wr_no_pending_trans           :  1;
        unsigned int csi_sysdata_axi4_128_rd_no_pending_trans          :  1;
        unsigned int csi_sysdata_axi4_128_wr_no_pending_trans          :  1;
        unsigned int dmatbu_sysdata_axi4_128_rd_no_pending_trans       :  1;
        unsigned int dmatbu_sysdata_axi4_128_wr_no_pending_trans       :  1;
        unsigned int peridbg_sysdata_apb4_32_rd_no_pending_trans       :  1;
        unsigned int peridbg_sysdata_apb4_32_wr_no_pending_trans       :  1;
        unsigned int peridbg_sysdata_axi4_64_rd_no_pending_trans       :  1;
        unsigned int peridbg_sysdata_axi4_64_wr_no_pending_trans       :  1;
        unsigned int peri_tcubist_sysdata_axi4_128_rd_no_pending_trans :  1;
        unsigned int peri_tcubist_sysdata_axi4_128_wr_no_pending_trans :  1;
        unsigned int sys0_sysdata_nsp_128_rd_no_pending_trans          :  1;
        unsigned int sys0_sysdata_nsp_128_wr_no_pending_trans          :  1;
        unsigned int sys0_sysdata_nsp_64_rd_no_pending_trans           :  1;
        unsigned int sys0_sysdata_nsp_64_wr_no_pending_trans           :  1;
        unsigned int sys0_sysdata_rt_nsp_64_rd_no_pending_trans        :  1;
        unsigned int sys0_sysdata_rt_nsp_64_wr_no_pending_trans        :  1;
        unsigned int sys1_sysdata_nsp_128_rd_no_pending_trans          :  1;
        unsigned int sys1_sysdata_nsp_128_wr_no_pending_trans          :  1;
        unsigned int sys1_sysdata_rt_nsp_64_rd_no_pending_trans        :  1;
        unsigned int sys1_sysdata_rt_nsp_64_wr_no_pending_trans        :  1;
        unsigned int syscfg_sysdata_cfg_nsp_32_rd_no_pending_trans     :  1;
        unsigned int syscfg_sysdata_cfg_nsp_32_wr_no_pending_trans     :  1;
        unsigned int sysdatatbu_sysdata_axi4_128_rd_no_pending_trans   :  1;
        unsigned int sysdatatbu_sysdata_axi4_128_wr_no_pending_trans   :  1;
        unsigned int xctrlddr_sysdata_ahblite_32_rd_no_pending_trans   :  1;
        unsigned int xctrlddr_sysdata_ahblite_32_wr_no_pending_trans   :  1;
        unsigned int sysdata_noc_ini_no_pending_trans_reserve0         :  1;
        unsigned int sysdata_noc_ini_no_pending_trans_reserve1         :  1;
        unsigned int sysdata_noc_ini_no_pending_trans_reserve2         :  1;
        unsigned int sysdata_noc_ini_no_pending_trans_reserve3         :  1;
    } reg;
} pctrl_sysdata_noc_ini_no_pending_trans_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysdata_sysdatatbu_axi4_128_tgt_no_pending_trans :  1;
        unsigned int sysdata_sysnub_nrt_axi4_256_tgt_no_pending_trans :  1;
        unsigned int sysdata_sysnub_rt_axi4_256_tgt_no_pending_trans  :  1;
        unsigned int sysdata_noc_service_rd_no_pending_trans          :  1;
        unsigned int sysdata_noc_service_wr_no_pending_trans          :  1;
        unsigned int sysdata_noc_tgt_no_pending_trans_reserve0        :  1;
        unsigned int sysdata_noc_tgt_no_pending_trans_reserve1        :  1;
        unsigned int sysdata_noc_tgt_no_pending_trans_reserve2        :  1;
        unsigned int sysdata_noc_tgt_no_pending_trans_reserve3        :  1;
        unsigned int sysdata_noc_tgt_no_pending_trans_reserve4        :  1;
        unsigned int sysdata_noc_tgt_no_pending_trans_reserve5        :  1;
        unsigned int sysdata_noc_tgt_no_pending_trans_reserve6        :  1;
        unsigned int sysdata_noc_tgt_no_pending_trans_reserve7        :  1;
        unsigned int sysdata_noc_tgt_no_pending_trans_reserve8        :  1;
        unsigned int sysdata_noc_tgt_no_pending_trans_reserve9        :  1;
        unsigned int sysdata_noc_tgt_no_pending_trans_reserve10       :  1;
        unsigned int sysdata_noc_tgt_no_pending_trans_reserve11       :  1;
        unsigned int sysdata_noc_tgt_no_pending_trans_reserve12       :  1;
        unsigned int sysdata_noc_tgt_no_pending_trans_reserve13       :  1;
        unsigned int sysdata_noc_tgt_no_pending_trans_reserve14       :  1;
        unsigned int sysdata_noc_tgt_no_pending_trans_reserve15       :  1;
        unsigned int sysdata_noc_tgt_no_pending_trans_reserve16       :  1;
        unsigned int sysdata_noc_tgt_no_pending_trans_reserve17       :  1;
        unsigned int sysdata_noc_tgt_no_pending_trans_reserve18       :  1;
        unsigned int sysdata_noc_tgt_no_pending_trans_reserve19       :  1;
        unsigned int sysdata_noc_tgt_no_pending_trans_reserve20       :  1;
        unsigned int sysdata_noc_tgt_no_pending_trans_reserve21       :  1;
        unsigned int sysdata_noc_tgt_no_pending_trans_reserve22       :  1;
        unsigned int sysdata_noc_tgt_no_pending_trans_reserve23       :  1;
        unsigned int sysdata_noc_tgt_no_pending_trans_reserve24       :  1;
        unsigned int sysdata_noc_tgt_no_pending_trans_reserve25       :  1;
        unsigned int sysdata_noc_tgt_no_pending_trans_reserve26       :  1;
    } reg;
} pctrl_sysdata_noc_tgt_no_pending_trans_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cpu_syscfg_axi4_64_ini_rd_no_pending_trans         :  1;
        unsigned int cpu_syscfg_axi4_64_ini_wr_no_pending_trans         :  1;
        unsigned int dmatbu_syscfg_axi4_64_ini_rd_no_pending_trans      :  1;
        unsigned int dmatbu_syscfg_axi4_64_ini_wr_no_pending_trans      :  1;
        unsigned int m2noc_syscfg_apb4_32_ini_rd_no_pending_trans       :  1;
        unsigned int m2noc_syscfg_apb4_32_ini_wr_no_pending_trans       :  1;
        unsigned int npucfg_syscfg_axi4_32_ini_rd_no_pending_trans      :  1;
        unsigned int npucfg_syscfg_axi4_32_ini_wr_no_pending_trans      :  1;
        unsigned int peridbg_syscfg_apb4_32_ini_rd_no_pending_trans     :  1;
        unsigned int peridbg_syscfg_apb4_32_ini_wr_no_pending_trans     :  1;
        unsigned int sys0_syscfg_nsp_64_ini_rd_no_pending_trans         :  1;
        unsigned int sys0_syscfg_nsp_64_ini_wr_no_pending_trans         :  1;
        unsigned int sys1_syscfg_nsp_32_ini_rd_no_pending_trans         :  1;
        unsigned int sys1_syscfg_nsp_32_ini_wr_no_pending_trans         :  1;
        unsigned int xctrlddr_syscfg_ahblite_32_ini_rd_no_pending_trans :  1;
        unsigned int xctrlddr_syscfg_ahblite_32_ini_wr_no_pending_trans :  1;
        unsigned int syscfg_noc_ini_no_pending_trans_reserve0           :  1;
        unsigned int syscfg_noc_ini_no_pending_trans_reserve1           :  1;
        unsigned int syscfg_noc_ini_no_pending_trans_reserve2           :  1;
        unsigned int syscfg_noc_ini_no_pending_trans_reserve3           :  1;
        unsigned int syscfg_noc_ini_no_pending_trans_reserve4           :  1;
        unsigned int syscfg_noc_ini_no_pending_trans_reserve5           :  1;
        unsigned int syscfg_noc_ini_no_pending_trans_reserve6           :  1;
        unsigned int syscfg_noc_ini_no_pending_trans_reserve7           :  1;
        unsigned int syscfg_noc_ini_no_pending_trans_reserve8           :  1;
        unsigned int syscfg_noc_ini_no_pending_trans_reserve9           :  1;
        unsigned int syscfg_noc_ini_no_pending_trans_reserve10          :  1;
        unsigned int syscfg_noc_ini_no_pending_trans_reserve11          :  1;
        unsigned int syscfg_noc_ini_no_pending_trans_reserve12          :  1;
        unsigned int syscfg_noc_ini_no_pending_trans_reserve13          :  1;
        unsigned int syscfg_noc_ini_no_pending_trans_reserve14          :  1;
        unsigned int syscfg_noc_ini_no_pending_trans_reserve15          :  1;
    } reg;
} pctrl_syscfg_noc_ini_no_pending_trans_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int syscfg_broadcast_mrpmpu_tgt_no_pending_trans :  1;
        unsigned int syscfg_broadcast_uhausa_tgt_no_pending_trans :  1;
        unsigned int syscfg_cfgsubsys_tgt_no_pending_trans        :  1;
        unsigned int syscfg_cpu_tgt_no_pending_trans              :  1;
        unsigned int syscfg_csi_tgt_no_pending_trans              :  1;
        unsigned int syscfg_dma_tgt_no_pending_trans              :  1;
        unsigned int syscfg_gpu_tgt_no_pending_trans              :  1;
        unsigned int syscfg_m1_tgt_no_pending_trans               :  1;
        unsigned int syscfg_m2_tgt_no_pending_trans               :  1;
        unsigned int syscfg_mfwperi_tgt_no_pending_trans          :  1;
        unsigned int syscfg_noc_service_tgt_no_pending_trans      :  1;
        unsigned int syscfg_npu_tgt_no_pending_trans              :  1;
        unsigned int syscfg_peridbg_tgt_no_pending_trans          :  1;
        unsigned int syscfg_perismmu_tgt_no_pending_trans         :  1;
        unsigned int syscfg_sys0_tgt_no_pending_trans             :  1;
        unsigned int syscfg_sys1_tgt_no_pending_trans             :  1;
        unsigned int syscfg_syscub_tgt_no_pending_trans           :  1;
        unsigned int syscfg_sysdata_tgt_no_pending_trans          :  1;
        unsigned int syscfg_xctrlddr_tgt_no_pending_trans         :  1;
        unsigned int syscfg_noc_tgt_no_pending_trans_reserve0     :  1;
        unsigned int syscfg_noc_tgt_no_pending_trans_reserve1     :  1;
        unsigned int syscfg_noc_tgt_no_pending_trans_reserve2     :  1;
        unsigned int syscfg_noc_tgt_no_pending_trans_reserve3     :  1;
        unsigned int syscfg_noc_tgt_no_pending_trans_reserve4     :  1;
        unsigned int syscfg_noc_tgt_no_pending_trans_reserve5     :  1;
        unsigned int syscfg_noc_tgt_no_pending_trans_reserve6     :  1;
        unsigned int syscfg_noc_tgt_no_pending_trans_reserve7     :  1;
        unsigned int syscfg_noc_tgt_no_pending_trans_reserve8     :  1;
        unsigned int syscfg_noc_tgt_no_pending_trans_reserve9     :  1;
        unsigned int syscfg_noc_tgt_no_pending_trans_reserve10    :  1;
        unsigned int syscfg_noc_tgt_no_pending_trans_reserve11    :  1;
        unsigned int syscfg_noc_tgt_no_pending_trans_reserve12    :  1;
    } reg;
} pctrl_syscfg_noc_tgt_no_pending_trans_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tmo_ispss_m2noc_apb4_32        :  1;
        unsigned int tmo_isp_tburt_data_axi4_128_w  :  1;
        unsigned int tmo_isp_tburt_data_axi4_128_r  :  1;
        unsigned int tmo_isp_tbunm1_data_axi4_128_w :  1;
        unsigned int tmo_isp_tbunm1_data_axi4_128_r :  1;
        unsigned int tmo_isp_tbunm0_data_axi4_128_w :  1;
        unsigned int tmo_isp_tbunm0_data_axi4_128_r :  1;
        unsigned int tmo_isp_router_cfg_axi4_32     :  1;
        unsigned int tmo_isp_noc_service            :  1;
        unsigned int tmo_isp_mcuss_cfg_axi4_32      :  1;
        unsigned int tmo_isp_dcdr_apb4_32           :  1;
        unsigned int tmo_isp_csi_apb4_32            :  1;
        unsigned int reserved_0                     : 20;
    } reg;
} pctrl_isp_noc_tgt_timeout_pctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ini_pe_stash_wr_no_pending_trans      :  1;
        unsigned int ini_pe_p1_wr_no_pending_trans         :  1;
        unsigned int ini_pe_p1_rd_no_pending_trans         :  1;
        unsigned int ini_pe_p0_wr_no_pending_trans         :  1;
        unsigned int ini_pe_p0_rd_no_pending_trans         :  1;
        unsigned int ini_mcuss_isp_cfg_wr_no_pending_trans :  1;
        unsigned int ini_mcuss_isp_cfg_rd_no_pending_trans :  1;
        unsigned int ini_m2sub_ispss_wr_no_pending_trans   :  1;
        unsigned int ini_m2sub_ispss_rd_no_pending_trans   :  1;
        unsigned int ini_gpdma_wr_no_pending_trans         :  1;
        unsigned int ini_gpdma_rd_no_pending_trans         :  1;
        unsigned int ini_fert_wr_no_pending_trans          :  1;
        unsigned int ini_fert_rd_no_pending_trans          :  1;
        unsigned int ini_fehr1_wr_no_pending_trans         :  1;
        unsigned int ini_fehr0_wr_no_pending_trans         :  1;
        unsigned int ini_fehd_wr_no_pending_trans          :  1;
        unsigned int ini_cvela_stash_wr_no_pending_trans   :  1;
        unsigned int ini_cvela_wr_no_pending_trans         :  1;
        unsigned int ini_cvela_rd_no_pending_trans         :  1;
        unsigned int ini_cvega_stash_wr_no_pending_trans   :  1;
        unsigned int ini_cvega_wr_no_pending_trans         :  1;
        unsigned int ini_cvega_rd_no_pending_trans         :  1;
        unsigned int ini_cmdma_wr_no_pending_trans         :  1;
        unsigned int ini_cmdma_rd_no_pending_trans         :  1;
        unsigned int ini_cmdma_cfg_wr_no_pending_trans     :  1;
        unsigned int ini_cmdma_cfg_rd_no_pending_trans     :  1;
        unsigned int ini_be_stash_wr_no_pending_trans      :  1;
        unsigned int ini_be_p1_wr_no_pending_trans         :  1;
        unsigned int ini_be_p1_rd_no_pending_trans         :  1;
        unsigned int ini_be_p0_wr_no_pending_trans         :  1;
        unsigned int ini_be_p0_rd_no_pending_trans         :  1;
        unsigned int reserved_0                            :  1;
    } reg;
} pctrl_isp_noc_ini_no_pending_trans_pctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tgt_ispss_m2noc_no_pending_trans        :  1;
        unsigned int tgt_isp_tburt_wr_no_pendin_trans        :  1;
        unsigned int tgt_isp_tburt_rd_no_pendin_trans        :  1;
        unsigned int tgt_isp_tbunm1_wr_no_pendin_trans       :  1;
        unsigned int tgt_isp_tbunm1_rd_no_pendin_trans       :  1;
        unsigned int tgt_isp_tbunm0_wr_no_pendin_trans       :  1;
        unsigned int tgt_isp_tbunm0_rd_no_pendin_trans       :  1;
        unsigned int tgt_isp_router_no_pending_trans         :  1;
        unsigned int tgt_isp_noc_service_wr_no_pending_trans :  1;
        unsigned int tgt_isp_noc_service_rd_no_pending_trans :  1;
        unsigned int tgt_isp_mcuss_no_pending_trans          :  1;
        unsigned int tgt_isp_dcdr_no_pending_trans           :  1;
        unsigned int tgt_isp_csi_no_pending_trans            :  1;
        unsigned int reserved_0                              : 19;
    } reg;
} pctrl_isp_noc_tgt_no_pending_trans_pctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tmo_mcuss_isp_cfg_axi4_32     :  1;
        unsigned int tmo_ispmcu_mcu_ub_axi4_64     :  1;
        unsigned int tmo_ispmcu_mcu_acels_axi4_128 :  1;
        unsigned int tmo_ispmcu_dcdr_apb4_32       :  1;
        unsigned int tmo_isp_mcu_noc_service       :  1;
        unsigned int reserved_0                    : 27;
    } reg;
} pctrl_isp_mcu_noc_tgt_timeout_pctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tgt_mcuss_isp_cfg_no_pending_trans          :  1;
        unsigned int tgt_mcu_ub_no_pending_trans                 :  1;
        unsigned int tgt_mcu_acels_no_pending_trans              :  1;
        unsigned int tgt_isp_mcu_dcdr_no_pending_trans           :  1;
        unsigned int tgt_isp_mcu_noc_service_wr_no_pending_trans :  1;
        unsigned int tgt_isp_mcu_noc_service_rd_no_pending_trans :  1;
        unsigned int ini_mcu_spp_wr_no_pending_trans             :  1;
        unsigned int ini_mcu_spp_rd_no_pending_trans             :  1;
        unsigned int ini_isp_mcuss_wr_no_pending_trans           :  1;
        unsigned int ini_isp_mcuss_rd_no_pending_trans           :  1;
        unsigned int ini_djtag_wr_no_pending_trans               :  1;
        unsigned int ini_djtag_rd_no_pending_trans               :  1;
        unsigned int reserved_0                                  : 20;
    } reg;
} pctrl_isp_mcu_noc_no_pending_trans_pctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tmo_venc_m2_data_axi4_256_w :  1;
        unsigned int tmo_venc_m2_data_axi4_256_r :  1;
        unsigned int tmo_venc_noc_service        :  1;
        unsigned int reserved_0                  : 29;
    } reg;
} pctrl_venc_noc_tgt_timeout_pctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tgt_venc_m2_wr_no_pending_trans          :  1;
        unsigned int tgt_venc_m2_rd_no_pending_trans          :  1;
        unsigned int tgt_venc_noc_service_wr_no_pending_trans :  1;
        unsigned int tgt_venc_noc_service_rd_no_pending_trans :  1;
        unsigned int ini_venc_dcdr_wr_no_pending_trans        :  1;
        unsigned int ini_venc_dcdr_rd_no_pending_trans        :  1;
        unsigned int ini_venc_p1_wr_no_pending_trans          :  1;
        unsigned int ini_venc_p1_rd_no_pending_trans          :  1;
        unsigned int ini_venc_p0_wr_no_pending_trans          :  1;
        unsigned int ini_venc_p0_rd_no_pending_trans          :  1;
        unsigned int reserved_0                               : 22;
    } reg;
} pctrl_venc_noc_no_pending_trans_pctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tmo_m2noc_syscfg_apb4_32        :  1;
        unsigned int tmo_m2noc_m2sub_apb4_32         :  1;
        unsigned int tmo_m2noc_m2nub_rt1_axi4_256_w  :  1;
        unsigned int tmo_m2noc_m2nub_rt1_axi4_256_r  :  1;
        unsigned int tmo_m2noc_m2nub_rt0_axi4_256_w  :  1;
        unsigned int tmo_m2noc_m2nub_rt0_axi4_256_r  :  1;
        unsigned int tmo_m2noc_m2nub_nrt1_axi4_256_w :  1;
        unsigned int tmo_m2noc_m2nub_nrt1_axi4_256_r :  1;
        unsigned int tmo_m2noc_m2nub_nrt0_axi4_256_w :  1;
        unsigned int tmo_m2noc_m2nub_nrt0_axi4_256_r :  1;
        unsigned int tmo_media2_noc_service          :  1;
        unsigned int reserved_0                      : 21;
    } reg;
} pctrl_media2_noc_tgt_timeout_pctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tgt_m2noc_syscfg_no_pending_trans          :  1;
        unsigned int tgt_m2noc_m2sub_no_pending_trans           :  1;
        unsigned int tgt_m2_nub_rt1_wr_no_pending_trans         :  1;
        unsigned int tgt_m2_nub_rt1_rd_no_pending_trans         :  1;
        unsigned int tgt_m2_nub_rt0_wr_no_pending_trans         :  1;
        unsigned int tgt_m2_nub_rt0_rd_no_pending_trans         :  1;
        unsigned int tgt_m2_nub_nrt1_wr_no_pending_trans        :  1;
        unsigned int tgt_m2_nub_nrt1_rd_no_pending_trans        :  1;
        unsigned int tgt_m2_nub_nrt0_wr_no_pending_trans        :  1;
        unsigned int tgt_m2_nub_nrt0_rd_no_pending_trans        :  1;
        unsigned int tgt_media2_noc_service_wr_no_pending_trans :  1;
        unsigned int tgt_media2_noc_service_rd_no_pending_trans :  1;
        unsigned int ini_venc_wr_no_pending_trans               :  1;
        unsigned int ini_venc_rd_no_pending_trans               :  1;
        unsigned int ini_m2_tcubist_wr_no_pending_trans         :  1;
        unsigned int ini_m2_tcubist_rd_no_pending_trans         :  1;
        unsigned int ini_tburt_wr_no_pending_trans              :  1;
        unsigned int ini_tburt_rd_no_pending_trans              :  1;
        unsigned int ini_tbunm1_wr_no_pending_trans             :  1;
        unsigned int ini_tbunm1_rd_no_pending_trans             :  1;
        unsigned int ini_tbunm0_wr_no_pending_trans             :  1;
        unsigned int ini_tbunm0_rd_no_pending_trans             :  1;
        unsigned int ini_tbull_wr_no_pending_trans              :  1;
        unsigned int ini_tbull_rd_no_pending_trans              :  1;
        unsigned int ini_m2sub_m2noc_wr_no_pending_trans        :  1;
        unsigned int ini_m2sub_m2noc_rd_no_pending_trans        :  1;
        unsigned int ini_ispss_m2noc_wr_no_pending_trans        :  1;
        unsigned int ini_ispss_m2noc_rd_no_pending_trans        :  1;
        unsigned int reserved_0                                 :  4;
    } reg;
} pctrl_media2_noc_no_pending_trans_pctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tmo_dpunoc_dpunub_rt1_axi4_256_w  :  1;
        unsigned int tmo_dpunoc_dpunub_rt1_axi4_256_r  :  1;
        unsigned int tmo_dpunoc_dpunub_rt0_axi4_256_w  :  1;
        unsigned int tmo_dpunoc_dpunub_rt0_axi4_256_r  :  1;
        unsigned int tmo_dpunoc_dpunub_nrt1_axi4_256_w :  1;
        unsigned int tmo_dpunoc_dpunub_nrt1_axi4_256_r :  1;
        unsigned int tmo_dpunoc_dpunub_nrt0_axi4_256_w :  1;
        unsigned int tmo_dpunoc_dpunub_nrt0_axi4_256_r :  1;
        unsigned int tmo_dpu_noc_service               :  1;
        unsigned int reserved_0                        : 23;
    } reg;
} pctrl_dpu_noc_tgt_timeout_pctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tgt_nub_rt1_wr_no_pending_trans         :  1;
        unsigned int tgt_nub_rt1_rd_no_pending_trans         :  1;
        unsigned int tgt_nub_rt0_wr_no_pending_trans         :  1;
        unsigned int tgt_nub_rt0_rd_no_pending_trans         :  1;
        unsigned int tgt_nub_nrt1_wr_no_pending_trans        :  1;
        unsigned int tgt_nub_nrt1_rd_no_pending_trans        :  1;
        unsigned int tgt_nub_nrt0_wr_no_pending_trans        :  1;
        unsigned int tgt_nub_nrt0_rd_no_pending_trans        :  1;
        unsigned int tgt_dpu_noc_service_wr_no_pending_trans :  1;
        unsigned int tgt_dpu_noc_service_rd_no_pending_trans :  1;
        unsigned int ini_dpu_tcubist_wr_no_pending_trans     :  1;
        unsigned int ini_dpu_tcubist_rd_no_pending_trans     :  1;
        unsigned int ini_p6_rt_rd_no_pending_trans           :  1;
        unsigned int ini_p5_rt_wr_no_pending_trans           :  1;
        unsigned int ini_p5_rt_rd_no_pending_trans           :  1;
        unsigned int ini_p4_nrt_wr_no_pending_trans          :  1;
        unsigned int ini_p4_nrt_rd_no_pending_trans          :  1;
        unsigned int ini_p3_nrt_rd_no_pending_trans          :  1;
        unsigned int ini_p2_rt_rd_no_pending_trans           :  1;
        unsigned int ini_p1_rt_rd_no_pending_trans           :  1;
        unsigned int ini_p0_rt_rd_no_pending_trans           :  1;
        unsigned int ini_dpu_dcdr_wr_no_pending_trans        :  1;
        unsigned int ini_dpu_dcdr_rd_no_pending_trans        :  1;
        unsigned int reserved_0                              :  9;
    } reg;
} pctrl_dpu_noc_no_pending_trans_pctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tmo_media1_noc_service         :  1;
        unsigned int tmo_m1noc_m1nub_rt_axi4_256_w  :  1;
        unsigned int tmo_m1noc_m1nub_rt_axi4_256_r  :  1;
        unsigned int tmo_m1noc_m1nub_nrt_axi4_256_w :  1;
        unsigned int tmo_m1noc_m1nub_nrt_axi4_256_r :  1;
        unsigned int reserved_0                     : 27;
    } reg;
} pctrl_media1_noc_tgt_timeout_pctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tgt_nub_rt_wr_no_pending_trans             :  1;
        unsigned int tgt_nub_rt_rd_no_pending_trans             :  1;
        unsigned int tgt_nub_nrt_wr_no_pending_trans            :  1;
        unsigned int tgt_nub_nrt_rd_no_pending_trans            :  1;
        unsigned int tgt_media1_noc_service_wr_no_pending_trans :  1;
        unsigned int tgt_media1_noc_service_rd_no_pending_trans :  1;
        unsigned int ini_m1_noc_veu_wr_no_pending_trans         :  1;
        unsigned int ini_m1_noc_veu_rd_no_pending_trans         :  1;
        unsigned int ini_m1_noc_vdec_wr_no_pending_trans        :  1;
        unsigned int ini_m1_noc_vdec_rd_no_pending_trans        :  1;
        unsigned int ini_m1_noc_tcubist_wr_no_pending_trans     :  1;
        unsigned int ini_m1_noc_tcubist_rd_no_pending_trans     :  1;
        unsigned int ini_m1_noc_dcdr_wr_no_pending_trans        :  1;
        unsigned int ini_m1_noc_dcdr_rd_no_pending_trans        :  1;
        unsigned int reserved_0                                 : 18;
    } reg;
} pctrl_media1_noc_no_pending_trans_pctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tmo_npu_vdsptcm_data_axi4_64    :  1;
        unsigned int tmo_npu_regcfg_apb4_32          :  1;
        unsigned int tmo_npu_peri_apb4_32            :  1;
        unsigned int tmo_npu_noc_service             :  1;
        unsigned int tmo_npu_mcutcm_data_ahb5_64     :  1;
        unsigned int tmo_npu_noc_reserve0            :  1;
        unsigned int tmo_npu_corecfg_apb4_32         :  1;
        unsigned int tmo_npu_ap_cfg_axi4_32          :  1;
        unsigned int tmo_noc2cub_rt_data_axi4_256_w  :  1;
        unsigned int tmo_noc2cub_rt_data_axi4_256_r  :  1;
        unsigned int tmo_noc2cub_nrt_data_axi4_256_w :  1;
        unsigned int tmo_noc2cub_nrt_data_axi4_256_r :  1;
        unsigned int reserved_0                      : 20;
    } reg;
} pctrl_npu_noc_tgt_timeout_pctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tgt_npu_vdsptcm_no_pending_trans        :  1;
        unsigned int tgt_npu_regcfg_no_pending_trans         :  1;
        unsigned int tgt_npu_peri_no_pending_trans           :  1;
        unsigned int tgt_npu_noc_service_wr_no_pending_trans :  1;
        unsigned int tgt_npu_noc_service_rd_no_pending_trans :  1;
        unsigned int tgt_npu_mcutcm_no_pending_trans         :  1;
        unsigned int tgt_npu_noc_no_pending_trans_reserve0   :  1;
        unsigned int tgt_npu_corecfg_no_pending_trans        :  1;
        unsigned int tgt_npu_ap_cfg_no_pending_trans         :  1;
        unsigned int tgt_noc2cub_rt_wr_no_pending_trans      :  1;
        unsigned int tgt_noc2cub_rt_rd_no_pending_trans      :  1;
        unsigned int tgt_noc2cub_nrt_wr_no_pending_trans     :  1;
        unsigned int tgt_noc2cub_nrt_rd_no_pending_trans     :  1;
        unsigned int ini_vdspsbi_npu_wr_no_pending_trans     :  1;
        unsigned int ini_vdspsbi_npu_rd_no_pending_trans     :  1;
        unsigned int ini_vdspid_npu_wr_no_pending_trans      :  1;
        unsigned int ini_vdspid_npu_rd_no_pending_trans      :  1;
        unsigned int ini_tcu_npu_wr_no_pending_trans         :  1;
        unsigned int ini_tcu_npu_rd_no_pending_trans         :  1;
        unsigned int ini_mcu_npu_wr_no_pending_trans         :  1;
        unsigned int ini_mcu_npu_rd_no_pending_trans         :  1;
        unsigned int ini_mcu_npu_cfg_wr_no_pending_trans     :  1;
        unsigned int ini_mcu_npu_cfg_rd_no_pending_trans     :  1;
        unsigned int ini_cp_npu_wr_no_pending_trans          :  1;
        unsigned int ini_cp_npu_rd_no_pending_trans          :  1;
        unsigned int ini_ap_npu_cfg_wr_no_pending_trans      :  1;
        unsigned int ini_ap_npu_cfg_rd_no_pending_trans      :  1;
        unsigned int ini_belltcu_npu_wr_no_pending_trans     :  1;
        unsigned int ini_belltcu_npu_rd_no_pending_trans     :  1;
        unsigned int reserved_0                              :  3;
    } reg;
} pctrl_npu_noc_no_pending_trans_pctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tmo_npucfg_syscfg_axi4_32 :  1;
        unsigned int tmo_npucfg_dcdr_apb4_32   :  1;
        unsigned int tmo_npu_cfg_noc_service   :  1;
        unsigned int tmo_ap_npu_cfg_axi4_32    :  1;
        unsigned int reserved_0                : 28;
    } reg;
} pctrl_npu_cfg_noc_tgt_timeout_pctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tgt_npucfg_syscfg_no_pending_trans          :  1;
        unsigned int tgt_npucfg_dcdr_no_pending_trans            :  1;
        unsigned int tgt_npu_cfg_noc_service_wr_no_pending_trans :  1;
        unsigned int tgt_npu_cfg_noc_service_rd_no_pending_trans :  1;
        unsigned int tgt_ap_npu_cfg_no_pending_trans             :  1;
        unsigned int ini_syscfg_npucfg_wr_no_pending_trans       :  1;
        unsigned int ini_syscfg_npucfg_rd_no_pending_trans       :  1;
        unsigned int ini_npu_ap_cfg_wr_no_pending_trans          :  1;
        unsigned int ini_npu_ap_cfg_rd_no_pending_trans          :  1;
        unsigned int reserved_0                                  : 23;
    } reg;
} pctrl_npu_cfg_noc_no_pending_trans_pctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_pcie0_mem_sd :  1;
        unsigned int sc_pcie1_mem_sd :  1;
        unsigned int sc_pcie2_mem_sd :  1;
        unsigned int sc_pcie3_mem_sd :  1;
        unsigned int sc_pcie4_mem_sd :  1;
        unsigned int sc_xgmac_mem_sd :  1;
        unsigned int sc_pcie0_mem_ds :  1;
        unsigned int sc_pcie1_mem_ds :  1;
        unsigned int sc_pcie2_mem_ds :  1;
        unsigned int sc_pcie3_mem_ds :  1;
        unsigned int sc_pcie4_mem_ds :  1;
        unsigned int sc_xgmac_mem_ds :  1;
        unsigned int reserved_0      :  4;
        unsigned int _bm_            : 16;
    } reg;
} pctrl_hss2_mem_lgroup0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_sdio_mem_sd     :  1;
        unsigned int sc_sdio_mem_ds     :  1;
        unsigned int sc_hss2_tcu_mem_sd :  1;
        unsigned int sc_hss2_tcu_mem_ds :  1;
        unsigned int reserved_0         : 12;
        unsigned int _bm_               : 16;
    } reg;
} pctrl_hss2_mem_lgroup1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_mem_sd_ack :  1;
        unsigned int pcie1_mem_sd_ack :  1;
        unsigned int pcie2_mem_sd_ack :  1;
        unsigned int pcie3_mem_sd_ack :  1;
        unsigned int pcie4_mem_sd_ack :  1;
        unsigned int xgmac_mem_sd_ack :  1;
        unsigned int pcie0_mem_ds_ack :  1;
        unsigned int pcie1_mem_ds_ack :  1;
        unsigned int pcie2_mem_ds_ack :  1;
        unsigned int pcie3_mem_ds_ack :  1;
        unsigned int pcie4_mem_ds_ack :  1;
        unsigned int xgmac_mem_ds_ack :  1;
        unsigned int reserved_0       : 20;
    } reg;
} pctrl_hss2_mem_lpstatus0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sdio_mem_sd_ack     :  1;
        unsigned int sdio_mem_ds_ack     :  1;
        unsigned int hss2_tcu_mem_ds_ack :  1;
        unsigned int hss2_tcu_mem_sd_ack :  1;
        unsigned int reserved_0          : 28;
    } reg;
} pctrl_hss2_mem_lpstatus1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_dsi_iso_en :  1;
        unsigned int reserved_0    : 15;
        unsigned int _bm_          : 16;
    } reg;
} pctrl_dsi_isolation_group0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_dsi0_mem_sd :  1;
        unsigned int sc_dsi1_mem_sd :  1;
        unsigned int sc_dsi0_mem_ds :  1;
        unsigned int sc_dsi1_mem_ds :  1;
        unsigned int reserved_0     : 12;
        unsigned int _bm_           : 16;
    } reg;
} pctrl_dsi_mem_lgroup0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsi0_mem_sd_ack :  1;
        unsigned int dsi1_mem_sd_ack :  1;
        unsigned int dsi0_mem_ds_ack :  1;
        unsigned int dsi1_mem_ds_ack :  1;
        unsigned int reserved_0      : 28;
    } reg;
} pctrl_dsi_mem_lpcstatus0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_csi_iso_en :  1;
        unsigned int reserved_0    : 15;
        unsigned int _bm_          : 16;
    } reg;
} pctrl_csi_isolation_group0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_csi_mem_ds :  1;
        unsigned int sc_csi_mem_sd :  1;
        unsigned int reserved_0    : 14;
        unsigned int _bm_          : 16;
    } reg;
} pctrl_csi_mem_lgroup0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_csi_mem_ds_ack :  1;
        unsigned int csi_mem_sd_ack    :  1;
        unsigned int reserved_0        : 30;
    } reg;
} pctrl_csi_mem_lpcstatus0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_media1_iso_en :  1;
        unsigned int reserved_0       : 15;
        unsigned int _bm_             : 16;
    } reg;
} pctrl_media1_isolation_group0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_media2_iso_en :  1;
        unsigned int reserved_0       : 15;
        unsigned int _bm_             : 16;
    } reg;
} pctrl_media2_isolation_group0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_satellite_mtcmos_en :  1;
        unsigned int reserved_0             : 15;
        unsigned int _bm_                   : 16;
    } reg;
} pctrl_satellite_power_group0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int satellite_mtcmos_ack :  1;
        unsigned int reserved_0           : 31;
    } reg;
} pctrl_satellite_power_status0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_satellite_iso_en :  1;
        unsigned int reserved_0          : 15;
        unsigned int _bm_                : 16;
    } reg;
} pctrl_satellite_isolation_group0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_satellite_mem_ds :  1;
        unsigned int sc_satellite_mem_sd :  1;
        unsigned int reserved_0          : 14;
        unsigned int _bm_                : 16;
    } reg;
} pctrl_satellite_mem_lgroup0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int satellite_mem_ds_ack :  1;
        unsigned int satellite_mem_sd_ack :  1;
        unsigned int reserved_0           : 30;
    } reg;
} pctrl_satellite_mem_lpstatus0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid_satcom_core1_mst :  5;
        unsigned int reserved_0              : 27;
    } reg;
} pctrl_partid_satcom_core1_mst_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid_satcom_core2_mst :  5;
        unsigned int reserved_0              : 27;
    } reg;
} pctrl_partid_satcom_core2_mst_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partid_satcom_dma_mst :  5;
        unsigned int reserved_0            : 27;
    } reg;
} pctrl_partid_satcom_dma_mst_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int procm_clear :  1;
        unsigned int reserved_0  : 31;
    } reg;
} pctrl_procm_clear_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int procm_ro_sel :  7;
        unsigned int reserved_0   : 25;
    } reg;
} pctrl_procm_ro_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int procm_timer_sel :  2;
        unsigned int reserved_0      : 30;
    } reg;
} pctrl_procm_timer_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int procm_ro_en :  1;
        unsigned int reserved_0  : 31;
    } reg;
} pctrl_procm_ro_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int procm_ro_clk_div :  1;
        unsigned int reserved_0       : 31;
    } reg;
} pctrl_procm_ro_clk_div_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int procm_ro_dbg_div :  6;
        unsigned int reserved_0       : 26;
    } reg;
} pctrl_procm_ro_dbg_div_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int procm_clk_gt :  1;
        unsigned int reserved_0   : 31;
    } reg;
} pctrl_procm_clk_gt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int procm_dout : 25;
        unsigned int reserved_0 :  7;
    } reg;
} pctrl_procm_dout_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_uha_data_sw_ret_mem_wg0_sd :  1;
        unsigned int sc_uha_data_sw_mem_wg1_sd     :  1;
        unsigned int sc_uha_data_sw_mem_wg2_sd     :  1;
        unsigned int sc_uha_data_sw_mem_wg3_sd     :  1;
        unsigned int sc_uha_data_sw_ret_mem_wg0_ds :  1;
        unsigned int sc_uha_data_sw_mem_wg1_ds     :  1;
        unsigned int sc_uha_data_sw_mem_wg2_ds     :  1;
        unsigned int sc_uha_data_sw_mem_wg3_ds     :  1;
        unsigned int sc_uha_tag_sw_ret_mem_sd      :  1;
        unsigned int sc_uha_tag_sw_ret_mem_ds      :  1;
        unsigned int sc_uha_db_sw_mem_sd           :  1;
        unsigned int sc_uha_db_sw_mem_ds           :  1;
        unsigned int reserved_0                    :  4;
        unsigned int _bm_                          : 16;
    } reg;
} pctrl_uha_mem_lgroup0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha0_data_ret_mem_wg0_sd_ack :  1;
        unsigned int uha0_data_mem_wg1_sd_ack     :  1;
        unsigned int uha0_data_mem_wg2_sd_ack     :  1;
        unsigned int uha0_data_mem_wg3_sd_ack     :  1;
        unsigned int uha0_data_ret_mem_wg0_ds_ack :  1;
        unsigned int uha0_data_mem_wg1_ds_ack     :  1;
        unsigned int uha0_data_mem_wg2_ds_ack     :  1;
        unsigned int uha0_data_mem_wg3_ds_ack     :  1;
        unsigned int uha0_tag_ret_mem_sd_ack      :  1;
        unsigned int uha0_tag_ret_mem_ds_ack      :  1;
        unsigned int uha0_db_mem_sd_ack           :  1;
        unsigned int uha0_db_mem_ds_ack           :  1;
        unsigned int reserved_0                   : 20;
    } reg;
} pctrl_uha_mem_lpstatus0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha1_data_ret_mem_wg0_sd_ack :  1;
        unsigned int uha1_data_mem_wg1_sd_ack     :  1;
        unsigned int uha1_data_mem_wg2_sd_ack     :  1;
        unsigned int uha1_data_mem_wg3_sd_ack     :  1;
        unsigned int uha1_data_ret_mem_wg0_ds_ack :  1;
        unsigned int uha1_data_mem_wg1_ds_ack     :  1;
        unsigned int uha1_data_mem_wg2_ds_ack     :  1;
        unsigned int uha1_data_mem_wg3_ds_ack     :  1;
        unsigned int uha1_tag_ret_mem_sd_ack      :  1;
        unsigned int uha1_tag_ret_mem_ds_ack      :  1;
        unsigned int uha1_db_mem_sd_ack           :  1;
        unsigned int uha1_db_mem_ds_ack           :  1;
        unsigned int reserved_0                   : 20;
    } reg;
} pctrl_uha_mem_lpstatus1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha2_data_ret_mem_wg0_sd_ack :  1;
        unsigned int uha2_data_mem_wg1_sd_ack     :  1;
        unsigned int uha2_data_mem_wg2_sd_ack     :  1;
        unsigned int uha2_data_mem_wg3_sd_ack     :  1;
        unsigned int uha2_data_ret_mem_wg0_ds_ack :  1;
        unsigned int uha2_data_mem_wg1_ds_ack     :  1;
        unsigned int uha2_data_mem_wg2_ds_ack     :  1;
        unsigned int uha2_data_mem_wg3_ds_ack     :  1;
        unsigned int uha2_tag_ret_mem_sd_ack      :  1;
        unsigned int uha2_tag_ret_mem_ds_ack      :  1;
        unsigned int uha2_db_mem_sd_ack           :  1;
        unsigned int uha2_db_mem_ds_ack           :  1;
        unsigned int reserved_0                   : 20;
    } reg;
} pctrl_uha_mem_lpstatus2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha3_data_ret_mem_wg0_sd_ack :  1;
        unsigned int uha3_data_mem_wg1_sd_ack     :  1;
        unsigned int uha3_data_mem_wg2_sd_ack     :  1;
        unsigned int uha3_data_mem_wg3_sd_ack     :  1;
        unsigned int uha3_data_ret_mem_wg0_ds_ack :  1;
        unsigned int uha3_data_mem_wg1_ds_ack     :  1;
        unsigned int uha3_data_mem_wg2_ds_ack     :  1;
        unsigned int uha3_data_mem_wg3_ds_ack     :  1;
        unsigned int uha3_tag_ret_mem_sd_ack      :  1;
        unsigned int uha3_tag_ret_mem_ds_ack      :  1;
        unsigned int uha3_db_mem_sd_ack           :  1;
        unsigned int uha3_db_mem_ds_ack           :  1;
        unsigned int reserved_0                   : 20;
    } reg;
} pctrl_uha_mem_lpstatus3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_ddr_iso_en :  1;
        unsigned int reserved_0    : 15;
        unsigned int _bm_          : 16;
    } reg;
} pctrl_ddr_isolation_group0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_xrdc_mtcmos_en :  1;
        unsigned int reserved_0        : 15;
        unsigned int _bm_              : 16;
    } reg;
} pctrl_xrdc_power_group0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrdc_mtcmos_ack :  1;
        unsigned int reserved_0      : 31;
    } reg;
} pctrl_xrdc_power_status0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_xrdc_iso_en :  1;
        unsigned int reserved_0     : 15;
        unsigned int _bm_           : 16;
    } reg;
} pctrl_xrdc_isolation_group0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_xrdc_mem_ds :  1;
        unsigned int sc_xrdc_mem_sd :  1;
        unsigned int reserved_0     : 14;
        unsigned int _bm_           : 16;
    } reg;
} pctrl_xrdc_mem_lgroup0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrdc_mem_ds_ack :  1;
        unsigned int xrdc_mem_sd_ack :  1;
        unsigned int reserved_0      : 30;
    } reg;
} pctrl_xrdc_mem_lpstatus0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_nopending_0 :  1;
        unsigned int reserved_0      : 31;
    } reg;
} pctrl_uha_nopending_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_nopending_1 :  1;
        unsigned int reserved_0      : 31;
    } reg;
} pctrl_uha_nopending_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_nopending_2 :  1;
        unsigned int reserved_0      : 31;
    } reg;
} pctrl_uha_nopending_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int uha_nopending_3 :  1;
        unsigned int reserved_0      : 31;
    } reg;
} pctrl_uha_nopending_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_comm_arprot_config :  2;
        unsigned int reserved_0             : 30;
    } reg;
} pctrl_sce_comm_arprot_config_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_comm_awprot_config :  2;
        unsigned int reserved_0             : 30;
    } reg;
} pctrl_sce_comm_awprot_config_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_comm_arqos :  3;
        unsigned int reserved_0     : 29;
    } reg;
} pctrl_sce_comm_arqos_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_comm_awqos :  3;
        unsigned int reserved_0     : 29;
    } reg;
} pctrl_sce_comm_awqos_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int perixrcc_nsfw_perror :  1;
        unsigned int reserved_0           : 31;
    } reg;
} pctrl_perixrcc_nsfw_perror_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int perixrcc_nsfw_pmid :  8;
        unsigned int reserved_0         : 24;
    } reg;
} pctrl_perixrcc_nsfw_pmid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int perixrcc_nsfw_paddr : 32;
    } reg;
} pctrl_perixrcc_nsfw_paddr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int perixrcc_nsfw_clear :  1;
        unsigned int reserved_0          : 31;
    } reg;
} pctrl_perixrcc_nsfw_clear_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peridma_nsfw_perror :  1;
        unsigned int reserved_0          : 31;
    } reg;
} pctrl_peridma_nsfw_perror_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peridma_nsfw_pmid :  8;
        unsigned int reserved_0        : 24;
    } reg;
} pctrl_peridma_nsfw_pmid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peridma_nsfw_paddr : 32;
    } reg;
} pctrl_peridma_nsfw_paddr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peridma_nsfw_clear :  1;
        unsigned int reserved_0         : 31;
    } reg;
} pctrl_peridma_nsfw_clear_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_smmu_nsfw_perror :  1;
        unsigned int reserved_0            : 31;
    } reg;
} pctrl_peri_smmu_nsfw_perror_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_smmu_nsfw_pmid :  8;
        unsigned int reserved_0          : 24;
    } reg;
} pctrl_peri_smmu_nsfw_pmid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_smmu_nsfw_paddr : 32;
    } reg;
} pctrl_peri_smmu_nsfw_paddr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_smmu_nsfw_clear :  1;
        unsigned int reserved_0           : 31;
    } reg;
} pctrl_peri_smmu_nsfw_clear_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pericfg_nsfw_inner_perror :  1;
        unsigned int reserved_0                : 31;
    } reg;
} pctrl_pericfg_nsfw_inner_perror_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pericfg_nsfw_inner_pmid :  8;
        unsigned int reserved_0              : 24;
    } reg;
} pctrl_pericfg_nsfw_inner_pmid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pericfg_nsfw_inner_paddr : 32;
    } reg;
} pctrl_pericfg_nsfw_inner_paddr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pericfg_nsfw_inner_clear :  1;
        unsigned int reserved_0               : 31;
    } reg;
} pctrl_pericfg_nsfw_inner_clear_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pericfg_nsfw_outer_perror :  1;
        unsigned int reserved_0                : 31;
    } reg;
} pctrl_pericfg_nsfw_outer_perror_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pericfg_nsfw_outer_pmid :  8;
        unsigned int reserved_0              : 24;
    } reg;
} pctrl_pericfg_nsfw_outer_pmid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pericfg_nsfw_outer_paddr : 32;
    } reg;
} pctrl_pericfg_nsfw_outer_paddr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pericfg_nsfw_outer_clear :  1;
        unsigned int reserved_0               : 31;
    } reg;
} pctrl_pericfg_nsfw_outer_clear_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pctrl_xctrlcpu_m3_nmi :  1;
        unsigned int reserved_0            : 31;
    } reg;
} pctrl_xctrlcpu_m3_nmi_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_etr_awqos :  3;
        unsigned int reserved_0    : 29;
    } reg;
} pctrl_dbg_etr_awqos_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int satcom_apb_nf_perror_error :  1;
        unsigned int reserved_0                 : 31;
    } reg;
} pctrl_satcom_apb_nf_perror_error_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int satcom_apb_nf_perror_mid :  8;
        unsigned int reserved_0               : 24;
    } reg;
} pctrl_satcom_apb_nf_perror_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int satcom_apb_nf_perror_addr : 32;
    } reg;
} pctrl_satcom_apb_nf_perror_addr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int satcom_apb_nf_clear :  1;
        unsigned int reserved_0          : 31;
    } reg;
} pctrl_satcom_apb_nf_clear_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int satcom_axi_nf_awerror_error :  1;
        unsigned int reserved_0                  : 31;
    } reg;
} pctrl_satcom_axi_nf_awerror_error_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int satcom_axi_nf_awerror_mid :  8;
        unsigned int reserved_0                : 24;
    } reg;
} pctrl_satcom_axi_nf_awerror_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int satcom_axi_nf_awerror_addr : 32;
    } reg;
} pctrl_satcom_axi_nf_awerror_addr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int satcom_axi_nf_clear :  1;
        unsigned int reserved_0          : 31;
    } reg;
} pctrl_satcom_axi_nf_clear_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int satcom_axi_nf_arerror_error :  1;
        unsigned int reserved_0                  : 31;
    } reg;
} pctrl_satcom_axi_nf_arerror_error_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int satcom_axi_nf_arerror_mid :  8;
        unsigned int reserved_0                : 24;
    } reg;
} pctrl_satcom_axi_nf_arerror_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int satcom_axi_nf_arerror_addr : 32;
    } reg;
} pctrl_satcom_axi_nf_arerror_addr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int broadcast_ddrcfg_sel :  4;
        unsigned int reserved_0           : 28;
    } reg;
} pctrl_broadcast_ddrcfg_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_cpu_top_mem_ds :  1;
        unsigned int sc_cpu_top_mem_sd :  1;
        unsigned int reserved_0        : 14;
        unsigned int _bm_              : 16;
    } reg;
} pctrl_cpu_mem_lgroup0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cpu_top_mem_ds_ack :  1;
        unsigned int cpu_top_mem_sd_ack :  1;
        unsigned int reserved_0         : 30;
    } reg;
} pctrl_cpu_mem_lpcstatus0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_xctrl_ddr_27_mask_en :  1;
        unsigned int intr_to_xctrl_ddr_3_mask_en  :  1;
        unsigned int intr_to_xctrl_ddr_4_mask_en  :  1;
        unsigned int reserved_0                   : 13;
        unsigned int _bm_                         : 16;
    } reg;
} pctrl_intr_to_xctrl_ddr_mask_en_s_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_xctrl_ddr_27_mask_status :  1;
        unsigned int intr_to_xctrl_ddr_3_mask_status  :  1;
        unsigned int intr_to_xctrl_ddr_4_mask_status  :  1;
        unsigned int reserved_0                       : 29;
    } reg;
} pctrl_intr_to_xctrl_ddr_mask_st_s_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_xctrl_ddr_27_raw_status :  1;
        unsigned int intr_to_xctrl_ddr_3_raw_status  :  1;
        unsigned int intr_to_xctrl_ddr_4_raw_status  :  1;
        unsigned int reserved_0                      : 29;
    } reg;
} pctrl_intr_to_xctrl_ddr_raw_st_s_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_acpu_90_mask_en  :  1;
        unsigned int intr_to_acpu_116_mask_en :  1;
        unsigned int intr_to_acpu_117_mask_en :  1;
        unsigned int reserved_0               : 13;
        unsigned int _bm_                     : 16;
    } reg;
} pctrl_intr_to_acpu_mask_en_s_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_acpu_90_mask_status  :  1;
        unsigned int intr_to_acpu_116_mask_status :  1;
        unsigned int intr_to_acpu_117_mask_status :  1;
        unsigned int reserved_0                   : 29;
    } reg;
} pctrl_intr_to_acpu_mask_st_s_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_acpu_90_raw_status  :  1;
        unsigned int intr_to_acpu_116_raw_status :  1;
        unsigned int intr_to_acpu_117_raw_status :  1;
        unsigned int reserved_0                  : 29;
    } reg;
} pctrl_intr_to_acpu_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_acpu_503_mask_en : 11;
        unsigned int reserved_0                     :  5;
        unsigned int _bm_                           : 16;
    } reg;
} pctrl_intr_merge_to_acpu_503_mask_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_acpu_503_mask_status : 11;
        unsigned int reserved_0                         : 21;
    } reg;
} pctrl_intr_merge_to_acpu_503_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_acpu_503_raw_status : 11;
        unsigned int reserved_0                        : 21;
    } reg;
} pctrl_intr_merge_to_acpu_503_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_xctrl_cpu_102_mask_en :  1;
        unsigned int reserved_0                    : 15;
        unsigned int _bm_                          : 16;
    } reg;
} pctrl_intr_to_xctrl_cpu_102_mask_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_xctrl_cpu_102_mask_status :  1;
        unsigned int reserved_0                        : 31;
    } reg;
} pctrl_intr_to_xctrl_cpu_102_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_to_xctrl_cpu_102_raw_status :  1;
        unsigned int reserved_0                       : 31;
    } reg;
} pctrl_intr_to_xctrl_cpu_102_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_xctrl_cpu_108_mask_en :  6;
        unsigned int reserved_0                          : 10;
        unsigned int _bm_                                : 16;
    } reg;
} pctrl_intr_merge_to_xctrl_cpu_108_mask_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_xctrl_cpu_108_mask_status :  6;
        unsigned int reserved_0                              : 26;
    } reg;
} pctrl_intr_merge_to_xctrl_cpu_108_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_xctrl_cpu_108_raw_status :  6;
        unsigned int reserved_0                             : 26;
    } reg;
} pctrl_intr_merge_to_xctrl_cpu_108_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_xctrl_cpu_209_mask_en :  8;
        unsigned int reserved_0                          :  8;
        unsigned int _bm_                                : 16;
    } reg;
} pctrl_intr_merge_to_xctrl_cpu_209_mask_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_xctrl_cpu_209_mask_status :  8;
        unsigned int reserved_0                              : 24;
    } reg;
} pctrl_intr_merge_to_xctrl_cpu_209_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_xctrl_cpu_209_raw_status :  8;
        unsigned int reserved_0                             : 24;
    } reg;
} pctrl_intr_merge_to_xctrl_cpu_209_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_acpu_552_mask_en :  6;
        unsigned int reserved_0                     : 10;
        unsigned int _bm_                           : 16;
    } reg;
} pctrl_intr_merge_to_acpu_552_mask_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_acpu_552_mask_status :  6;
        unsigned int reserved_0                         : 26;
    } reg;
} pctrl_intr_merge_to_acpu_552_mask_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int intr_merge_to_acpu_552_raw_status :  6;
        unsigned int reserved_0                        : 26;
    } reg;
} pctrl_intr_merge_to_acpu_552_raw_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int timer_s_en :  8;
        unsigned int reserved_0 : 24;
    } reg;
} pctrl_timer_s_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_timer_s_1_pause :  1;
        unsigned int peri_timer_s_2_pause :  1;
        unsigned int peri_timer_s_3_pause :  1;
        unsigned int peri_timer_s_4_pause :  1;
        unsigned int reserved_0           : 12;
        unsigned int _bm_                 : 16;
    } reg;
} pctrl_timer_s_pause_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_wdt2_pause :  1;
        unsigned int peri_wdt3_pause :  1;
        unsigned int reserved_0      : 14;
        unsigned int _bm_            : 16;
    } reg;
} pctrl_wdt_s_pause_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmpu_bypass_pctrl :  4;
        unsigned int reserved_0        : 28;
    } reg;
} pctrl_pmpu_bypass_pctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xctrl_cpu_pctrl_status : 32;
    } reg;
} pctrl_xctrl_cpu_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xctrl_ddr_pctrl_status : 32;
    } reg;
} pctrl_xctrl_ddr_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int testpin_sel_cfg_pctrl : 32;
    } reg;
} pctrl_testpin_sel_cfg_pctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int testpin_pericfg_sel :  4;
        unsigned int reserved_0          : 28;
    } reg;
} pctrl_testpin_pericfg_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_sec_arprot_config :  2;
        unsigned int reserved_0            : 30;
    } reg;
} pctrl_sce_sec_arprot_config_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_sec_awprot_config :  2;
        unsigned int reserved_0            : 30;
    } reg;
} pctrl_sce_sec_awprot_config_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_sec_arqos :  3;
        unsigned int reserved_0    : 29;
    } reg;
} pctrl_sce_sec_arqos_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_sec_awqos :  3;
        unsigned int reserved_0    : 29;
    } reg;
} pctrl_sce_sec_awqos_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dmc_intlv_mode :  2;
        unsigned int reserved_0     : 30;
    } reg;
} pctrl_sys_cub_scram_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ub_aa_addr_scrb_sel :  1;
        unsigned int reserved_0          : 31;
    } reg;
} pctrl_ub_aa_addr_scrb_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ub_ddr_type :  1;
        unsigned int reserved_0  : 31;
    } reg;
} pctrl_ub_ddr_type_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ub_phma_en :  1;
        unsigned int reserved_0 : 31;
    } reg;
} pctrl_ub_phma_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ub_subchn_bit_id :  6;
        unsigned int reserved_0       : 26;
    } reg;
} pctrl_ub_subchn_bit_id_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ub_phma_space :  8;
        unsigned int reserved_0    : 24;
    } reg;
} pctrl_ub_phma_space_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ub_ddr_space :  8;
        unsigned int reserved_0   : 24;
    } reg;
} pctrl_ub_ddr_space_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ub_subchn_addr_mask_l : 32;
    } reg;
} pctrl_ub_subchn_addr_mask_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ub_subchn_addr_mask_h :  6;
        unsigned int reserved_0            : 26;
    } reg;
} pctrl_ub_subchn_addr_mask_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ub_subchn_scrb_en :  1;
        unsigned int reserved_0        : 31;
    } reg;
} pctrl_ub_subchn_scrb_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int syscub_paxc_tmo_en :  1;
        unsigned int reserved_0         : 31;
    } reg;
} pctrl_syscub_paxc_tmo_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpu_paxc_tmo_en :  1;
        unsigned int reserved_0      : 31;
    } reg;
} pctrl_gpu_paxc_tmo_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dispcub_paxc_tmo_en :  1;
        unsigned int reserved_0          : 31;
    } reg;
} pctrl_dispcub_paxc_tmo_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int m1cub_paxc_tmo_en :  1;
        unsigned int reserved_0        : 31;
    } reg;
} pctrl_m1cub_paxc_tmo_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int m2cub_paxc_tmo_en :  1;
        unsigned int reserved_0        : 31;
    } reg;
} pctrl_m2cub_paxc_tmo_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cpu_cub_s_pwr_sys_req :  1;
        unsigned int reserved_0            : 31;
    } reg;
} pctrl_cpu_cub_s_pwr_sys_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cpu_cub_s_pwr_sys_ack :  1;
        unsigned int reserved_0            : 31;
    } reg;
} pctrl_cpu_cub_s_pwr_sys_ack_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysmem01_pwr_sys_req :  1;
        unsigned int reserved_0           : 31;
    } reg;
} pctrl_sysmem01_pwr_sys_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysmem01_pwr_sys_ack :  1;
        unsigned int reserved_0           : 31;
    } reg;
} pctrl_sysmem01_pwr_sys_ack_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysmem23_pwr_sys_req :  1;
        unsigned int reserved_0           : 31;
    } reg;
} pctrl_sysmem23_pwr_sys_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysmem23_pwr_sys_ack :  1;
        unsigned int reserved_0           : 31;
    } reg;
} pctrl_sysmem23_pwr_sys_ack_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int disp_cub_pwr_sys_req :  1;
        unsigned int reserved_0           : 31;
    } reg;
} pctrl_disp_cub_pwr_sys_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int disp_cub_pwr_sys_ack :  1;
        unsigned int reserved_0           : 31;
    } reg;
} pctrl_disp_cub_pwr_sys_ack_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int m1cub_pwr_sys_req           :  1;
        unsigned int m1cub_pwr_sys_req_in_syscub :  1;
        unsigned int reserved_0                  : 14;
        unsigned int _bm_                        : 16;
    } reg;
} pctrl_m1cub_pwr_sys_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int m1cub_pwr_sys_ack :  1;
        unsigned int reserved_0        : 31;
    } reg;
} pctrl_m1cub_pwr_sys_ack_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int m1cub_pwr_sys_ack_in_syscub :  1;
        unsigned int reserved_0                  : 31;
    } reg;
} pctrl_m1cub_pwr_sys_ack_in_syscub_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int m2cub_pwr_sys_req :  1;
        unsigned int reserved_0        : 31;
    } reg;
} pctrl_m2cub_pwr_sys_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int m2cub_pwr_sys_ack :  1;
        unsigned int reserved_0        : 31;
    } reg;
} pctrl_m2cub_pwr_sys_ack_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpu_cub_pwr_sys_req :  1;
        unsigned int reserved_0          : 31;
    } reg;
} pctrl_gpu_cub_pwr_sys_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpu_cub_pwr_sys_ack :  1;
        unsigned int reserved_0          : 31;
    } reg;
} pctrl_gpu_cub_pwr_sys_ack_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int syscub_pwr_sys_req :  1;
        unsigned int reserved_0         : 31;
    } reg;
} pctrl_syscub_pwr_sys_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int syscub_pwr_sys_ack :  1;
        unsigned int reserved_0         : 31;
    } reg;
} pctrl_syscub_pwr_sys_ack_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int gpucub_lpsync_clk_gt_bypass :  1;
        unsigned int reserved_0                  : 31;
    } reg;
} pctrl_gpucub_lpsync_clk_gt_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dispcub_lpsync_clk_gt_bypass :  1;
        unsigned int reserved_0                   : 31;
    } reg;
} pctrl_dispcub_lpsync_clk_gt_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int m1cub_lpsync_clk_gt_bypass :  1;
        unsigned int reserved_0                 : 31;
    } reg;
} pctrl_m1cub_lpsync_clk_gt_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int m2cub_lpsync_clk_gt_bypass :  1;
        unsigned int reserved_0                 : 31;
    } reg;
} pctrl_m2cub_lpsync_clk_gt_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int syscub_lpsync_clk_gt_bypass :  1;
        unsigned int reserved_0                  : 31;
    } reg;
} pctrl_syscub_lpsync_clk_gt_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cpucub_lpsync_clk_gt_bypass :  1;
        unsigned int reserved_0                  : 31;
    } reg;
} pctrl_cpucub_lpsync_clk_gt_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysmem01_lpsync_clk_gt_bypass :  1;
        unsigned int reserved_0                    : 31;
    } reg;
} pctrl_sysmem01_lpsync_clk_gt_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sysmem23_lpsync_clk_gt_bypass :  1;
        unsigned int reserved_0                    : 31;
    } reg;
} pctrl_sysmem23_lpsync_clk_gt_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ub_usa_tmo_en :  1;
        unsigned int reserved_0    : 31;
    } reg;
} pctrl_ub_usa_tmo_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ub_checkbit_syscub_top : 16;
        unsigned int reserved_0             : 16;
    } reg;
} pctrl_ub_checkbit_syscub_top_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ub_checkbit_sysmem : 16;
        unsigned int reserved_0         : 16;
    } reg;
} pctrl_ub_checkbit_sysmem_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_mem_ctrl_bus_low : 32;
    } reg;
} pctrl_peri_mem_ctrl_bus_low_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_mem_ctrl_bus_mid : 32;
    } reg;
} pctrl_peri_mem_ctrl_bus_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_mem_ctrl_bus_high : 32;
    } reg;
} pctrl_peri_mem_ctrl_bus_high_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int broadcast2ddr_adb400_pwrq_permit_deny_sar_cha :  1;
        unsigned int reserved_0                                    :  3;
        unsigned int broadcast2ddr_adb400_pwrqrens_cha             :  1;
        unsigned int reserved_1                                    : 27;
    } reg;
} pctrl_ddr_pwrl_ctrl_cha_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int broadcast2ddr_adb400_pwrq_permit_deny_sar_chb :  1;
        unsigned int reserved_0                                    :  3;
        unsigned int broadcast2ddr_adb400_pwrqrens_chb             :  1;
        unsigned int reserved_1                                    : 27;
    } reg;
} pctrl_ddr_pwrl_ctrl_chb_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int broadcast2ddr_adb400_pwrq_permit_deny_sar_chc :  1;
        unsigned int reserved_0                                    :  3;
        unsigned int broadcast2ddr_adb400_pwrqrens_chc             :  1;
        unsigned int reserved_1                                    : 27;
    } reg;
} pctrl_ddr_pwrl_ctrl_chc_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int broadcast2ddr_adb400_pwrq_permit_deny_sar_chd :  1;
        unsigned int reserved_0                                    :  3;
        unsigned int broadcast2ddr_adb400_pwrqrens_chd             :  1;
        unsigned int reserved_1                                    : 27;
    } reg;
} pctrl_ddr_pwrl_ctrl_chd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int broadcast2ddr_adb400_pwrqacceptns_cha :  1;
        unsigned int broadcast2ddr_adb400_pwrqdenys_cha    :  1;
        unsigned int broadcast2ddr_adb400_pwrqactives_cha  :  1;
        unsigned int reserved_0                            : 29;
    } reg;
} pctrl_ddr_status_cha_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int broadcast2ddr_adb400_pwrqacceptns_chb :  1;
        unsigned int broadcast2ddr_adb400_pwrqdenys_chb    :  1;
        unsigned int broadcast2ddr_adb400_pwrqactives_chb  :  1;
        unsigned int reserved_0                            : 29;
    } reg;
} pctrl_ddr_status_chb_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int broadcast2ddr_adb400_pwrqacceptns_chc :  1;
        unsigned int broadcast2ddr_adb400_pwrqdenys_chc    :  1;
        unsigned int broadcast2ddr_adb400_pwrqactives_chc  :  1;
        unsigned int reserved_0                            : 29;
    } reg;
} pctrl_ddr_status_chc_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int broadcast2ddr_adb400_pwrqacceptns_chd :  1;
        unsigned int broadcast2ddr_adb400_pwrqdenys_chd    :  1;
        unsigned int broadcast2ddr_adb400_pwrqactives_chd  :  1;
        unsigned int reserved_0                            : 29;
    } reg;
} pctrl_ddr_status_chd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_pctrl_hwffc_ack_step0_cha :  1;
        unsigned int ddr_pctrl_hwffc_ack_step0_chb :  1;
        unsigned int ddr_pctrl_hwffc_ack_step0_chc :  1;
        unsigned int ddr_pctrl_hwffc_ack_step0_chd :  1;
        unsigned int ddr_pctrl_hwffc_ack_step1_cha :  1;
        unsigned int ddr_pctrl_hwffc_ack_step1_chb :  1;
        unsigned int ddr_pctrl_hwffc_ack_step1_chc :  1;
        unsigned int ddr_pctrl_hwffc_ack_step1_chd :  1;
        unsigned int reserved_0                    : 24;
    } reg;
} pctrl_ddr_hwffc_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_sys_cdb_slv_pwr_req_cha :  1;
        unsigned int reserved_0                  : 31;
    } reg;
} pctrl_ddr_cdb_pwr_ctrl_cha_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_sys_cdb_slv_pwr_req_chb :  1;
        unsigned int reserved_0                  : 31;
    } reg;
} pctrl_ddr_cdb_pwr_ctrl_chb_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_sys_cdb_slv_pwr_req_chc :  1;
        unsigned int reserved_0                  : 31;
    } reg;
} pctrl_ddr_cdb_pwr_ctrl_chc_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_sys_cdb_slv_pwr_req_chd :  1;
        unsigned int reserved_0                  : 31;
    } reg;
} pctrl_ddr_cdb_pwr_ctrl_chd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_sys_cdb_slv_pwr_ack_cha :  1;
        unsigned int reserved_0                  : 31;
    } reg;
} pctrl_ddr_cdb_pwr_status_cha_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_sys_cdb_slv_pwr_ack_chb :  1;
        unsigned int reserved_0                  : 31;
    } reg;
} pctrl_ddr_cdb_pwr_status_chb_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_sys_cdb_slv_pwr_ack_chc :  1;
        unsigned int reserved_0                  : 31;
    } reg;
} pctrl_ddr_cdb_pwr_status_chc_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ddr_sys_cdb_slv_pwr_ack_chd :  1;
        unsigned int reserved_0                  : 31;
    } reg;
} pctrl_ddr_cdb_pwr_status_chd_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tpc_addr_mask0_pctrl : 32;
    } reg;
} pctrl_tpc_addr_mask0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tpc_addr_mask1_pctrl : 32;
    } reg;
} pctrl_tpc_addr_mask1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tpc_scar_en :  1;
        unsigned int reserved_0  : 31;
    } reg;
} pctrl_tpc_scar_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int npu_subchip_pwr_sys_ack_pctrl :  1;
        unsigned int reserved_0                    : 31;
    } reg;
} pctrl_npu_subchip_pwr_sys_ack_pctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int npu_subchip_pwr_sys_req_pctrl :  1;
        unsigned int reserved_0                    : 31;
    } reg;
} pctrl_npu_subchip_pwr_sys_req_pctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int npu_subsys_pwr_sys_ack_pctrl :  1;
        unsigned int reserved_0                   : 31;
    } reg;
} pctrl_npu_subsys_pwr_sys_ack_pctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int npu_subsys_pwr_sys_req_pctrl :  1;
        unsigned int reserved_0                   : 31;
    } reg;
} pctrl_npu_subsys_pwr_sys_req_pctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int npu_paxc_tmo_en_pctrl :  1;
        unsigned int reserved_0            : 31;
    } reg;
} pctrl_npu_paxc_tmo_en_pctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_timer_ns_intr_mask :  8;
        unsigned int reserved_0              :  8;
        unsigned int _bm_                    : 16;
    } reg;
} pctrl_peri_timer_ns_intr_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_timer_s_intr_mask :  8;
        unsigned int reserved_0             :  8;
        unsigned int _bm_                   : 16;
    } reg;
} pctrl_peri_timer_s_intr_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_wdt_ns_intr_mask :  2;
        unsigned int reserved_0            : 14;
        unsigned int _bm_                  : 16;
    } reg;
} pctrl_peri_wdt_ns_intr_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_wdt_s_intr_mask :  2;
        unsigned int reserved_0           : 14;
        unsigned int _bm_                 : 16;
    } reg;
} pctrl_peri_wdt_s_intr_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_uart_ns_intr_mask :  4;
        unsigned int reserved_0             : 12;
        unsigned int _bm_                   : 16;
    } reg;
} pctrl_peri_uart_ns_intr_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipc0_s_intr_mask_l : 16;
        unsigned int _bm_               : 16;
    } reg;
} pctrl_ipc0_s_intr_mask_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipc0_s_intr_mask_h : 16;
        unsigned int _bm_               : 16;
    } reg;
} pctrl_ipc0_s_intr_mask_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipc1_ns_intr_mask_l : 16;
        unsigned int _bm_                : 16;
    } reg;
} pctrl_ipc1_ns_intr_mask_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipc1_ns_intr_mask_h : 16;
        unsigned int _bm_                : 16;
    } reg;
} pctrl_ipc1_ns_intr_mask_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipc2_ns_intr_mask_l : 16;
        unsigned int _bm_                : 16;
    } reg;
} pctrl_ipc2_ns_intr_mask_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipc2_ns_intr_mask_h : 16;
        unsigned int _bm_                : 16;
    } reg;
} pctrl_ipc2_ns_intr_mask_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipc3_ns_intr_mask_l : 16;
        unsigned int _bm_                : 16;
    } reg;
} pctrl_ipc3_ns_intr_mask_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipc3_ns_intr_mask_h : 16;
        unsigned int _bm_                : 16;
    } reg;
} pctrl_ipc3_ns_intr_mask_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dmc_intlv_mode_lock        :  1;
        unsigned int ub_aa_addr_scrb_sel_lock   :  1;
        unsigned int ub_ddr_type_lock           :  1;
        unsigned int ub_phma_en_lock            :  1;
        unsigned int ub_subchn_bit_id_lock      :  1;
        unsigned int ub_phma_space_lock         :  1;
        unsigned int ub_ddr_space_lock          :  1;
        unsigned int ub_subchn_addr_mask_l_lock :  1;
        unsigned int ub_subchn_addr_mask_h_lock :  1;
        unsigned int ub_subchn_scrb_en_lock     :  1;
        unsigned int reserved_0                 : 22;
    } reg;
} pctrl_ub_lock_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_comm_ns_sid0 :  8;
        unsigned int reserved_0       : 24;
    } reg;
} pctrl_sce_comm_ns_sid0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_comm_ns_sid1 :  8;
        unsigned int reserved_0       : 24;
    } reg;
} pctrl_sce_comm_ns_sid1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_ns_sid0 :  8;
        unsigned int reserved_0   : 24;
    } reg;
} pctrl_xrcp_ns_sid0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int perfctrl_ns_sid0 :  8;
        unsigned int reserved_0       : 24;
    } reg;
} pctrl_perfctrl_ns_sid0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmhub_ns_sid :  8;
        unsigned int reserved_0   : 24;
    } reg;
} pctrl_pmhub_ns_sid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_sec_ns_sid0 :  8;
        unsigned int reserved_0      : 24;
    } reg;
} pctrl_sce_sec_ns_sid0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_comm_s_sid0 :  8;
        unsigned int reserved_0      : 24;
    } reg;
} pctrl_sce_comm_s_sid0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_sec_s_sid0 :  8;
        unsigned int reserved_0     : 24;
    } reg;
} pctrl_sce_sec_s_sid0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmhub_s_sid :  8;
        unsigned int reserved_0  : 24;
    } reg;
} pctrl_pmhub_s_sid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_comm_ns_ssid0 :  8;
        unsigned int reserved_0        : 24;
    } reg;
} pctrl_sce_comm_ns_ssid0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_comm_ns_ssid1 :  8;
        unsigned int reserved_0        : 24;
    } reg;
} pctrl_sce_comm_ns_ssid1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_comm_ns_ssidv0 :  1;
        unsigned int reserved_0         : 31;
    } reg;
} pctrl_sce_comm_ns_ssidv0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_comm_ns_ssidv1 :  1;
        unsigned int reserved_0         : 31;
    } reg;
} pctrl_sce_comm_ns_ssidv1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_ns_ssid0 :  8;
        unsigned int reserved_0    : 24;
    } reg;
} pctrl_xrcp_ns_ssid0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int xrcp_ns_ssidv0 :  1;
        unsigned int reserved_0     : 31;
    } reg;
} pctrl_xrcp_ns_ssidv0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmhub_ns_ssid :  8;
        unsigned int reserved_0    : 24;
    } reg;
} pctrl_pmhub_ns_ssid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmhub_ns_ssidv :  1;
        unsigned int reserved_0     : 31;
    } reg;
} pctrl_pmhub_ns_ssidv_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int perfctrl_ns_ssid0 :  8;
        unsigned int reserved_0        : 24;
    } reg;
} pctrl_perfctrl_ns_ssid0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int perfctrl_ns_ssidv :  1;
        unsigned int reserved_0        : 31;
    } reg;
} pctrl_perfctrl_ns_ssidv_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_sec_ns_ssid0 :  8;
        unsigned int reserved_0       : 24;
    } reg;
} pctrl_sce_sec_ns_ssid0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_sec_ns_ssidv0 :  1;
        unsigned int reserved_0        : 31;
    } reg;
} pctrl_sce_sec_ns_ssidv0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_comm_s_ssid0 :  8;
        unsigned int reserved_0       : 24;
    } reg;
} pctrl_sce_comm_s_ssid0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_comm_s_ssidv0 :  1;
        unsigned int reserved_0        : 31;
    } reg;
} pctrl_sce_comm_s_ssidv0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_dma1_ssid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} pctrl_peri_dma1_ssid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_dma0_ssid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} pctrl_peri_dma0_ssid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_dma1_ssidv :  1;
        unsigned int reserved_0      : 31;
    } reg;
} pctrl_peri_dma1_ssidv_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int peri_dma0_ssidv :  1;
        unsigned int reserved_0      : 31;
    } reg;
} pctrl_peri_dma0_ssidv_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_sec_s_ssid0 :  8;
        unsigned int reserved_0      : 24;
    } reg;
} pctrl_sce_sec_s_ssid0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sce_sec_s_ssidv0 :  1;
        unsigned int reserved_0       : 31;
    } reg;
} pctrl_sce_sec_s_ssidv0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmhub_s_ssid :  8;
        unsigned int reserved_0   : 24;
    } reg;
} pctrl_pmhub_s_ssid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmhub_s_ssidv :  1;
        unsigned int reserved_0    : 31;
    } reg;
} pctrl_pmhub_s_ssidv_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dv_verify  : 32;
    } reg;
} pctrl_dv_verify_t;

#endif
