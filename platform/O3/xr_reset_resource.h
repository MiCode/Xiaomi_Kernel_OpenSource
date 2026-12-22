/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * License version 2, as published by the Free Software Foundation, and
 *
 * GNU General Public License for more details.
 */

#ifndef __XR_RESET_RESOURCE_H__
#define __XR_RESET_RESOURCE_H__

#define XR_RESET_ID_PERI  0
#define XR_RESET_ID_LPIS  1
#define XR_RESET_ID_LMS   2
#define XR_RESET_ID_HSS2  3
#define XR_RESET_ID_CNT   4

#define XR_PERI_PRST_SPINLOCK   0
#define XR_PERI_PRST_TIMER_NS   1
#define XR_PERI_RST_TIMER0      2
#define XR_PERI_RST_TIMER1      3
#define XR_PERI_RST_TIMER2      4
#define XR_PERI_RST_TIMER3      5
#define XR_PERI_PRST_IPC1       6
#define XR_PERI_PRST_IPC2       7
#define XR_PERI_RST_SPI2        8
#define XR_PERI_RST_SPI3        9
#define XR_PERI_RST_SPI4        10
#define XR_PERI_RST_SPI5        11
#define XR_PERI_RST_SPI6        12
#define XR_PERI_RST_SPI8        13
#define XR_PERI_PRST_I2C0       14
#define XR_PERI_PRST_I2C1       15
#define XR_PERI_PRST_I2C2       16
#define XR_PERI_PRST_I2C3       17
#define XR_PERI_PRST_I2C4       18
#define XR_PERI_PRST_I2C5       19
#define XR_PERI_PRST_I2C6       20
#define XR_PERI_PRST_I2C7       21
#define XR_PERI_PRST_I2C8       22
#define XR_PERI_PRST_I2C9       23
#define XR_PERI_PRST_I2C11      24
#define XR_PERI_PRST_I2C12      25
#define XR_PERI_PRST_I2C13      26
#define XR_PERI_PRST_I2C14      27
#define XR_PERI_PRST_I2C15      28
#define XR_PERI_PRST_I2C16      29
#define XR_PERI_PRST_I2C17      30
#define XR_PERI_PRST_I2C18      31
#define XR_PERI_PRST_I2C19      32
#define XR_PERI_RST_I2C0        33
#define XR_PERI_RST_I2C1        34
#define XR_PERI_RST_I2C2        35
#define XR_PERI_RST_I2C3        36
#define XR_PERI_RST_I2C4        37
#define XR_PERI_RST_I2C5        38
#define XR_PERI_RST_I2C6        39
#define XR_PERI_RST_I2C7        40
#define XR_PERI_RST_I2C8        41
#define XR_PERI_RST_I2C9        42
#define XR_PERI_RST_I2C11       43
#define XR_PERI_RST_I2C12       44
#define XR_PERI_RST_I2C13       45
#define XR_PERI_RST_I2C14       46
#define XR_PERI_RST_I2C15       47
#define XR_PERI_RST_I2C16       48
#define XR_PERI_RST_I2C17       49
#define XR_PERI_RST_I2C18       50
#define XR_PERI_RST_I2C19       51
#define XR_PERI_RST_DMA0        52
#define XR_PERI_RST_DMA1        53
#define XR_PERI_RST_DMA0_TPC    54
#define XR_PERI_RST_DMA1_TPC    55
#define XR_PERI_RST_PWM0        56
#define XR_PERI_RST_PWM1        57
#define XR_PERI_RST_UART0       58
#define XR_PERI_RST_UART1       59
#define XR_PERI_RST_UART2       60
#define XR_PERI_RST_UART3       61
#define XR_PERI_RST_UART4       62
#define XR_PERI_RST_UART5       63
#define XR_PERI_RST_UART6       64
#define XR_PERI_RST_UART7       65
#define XR_PERI_RST_UART15      66
#define XR_PERI_RST_I3C0        67
#define XR_PERI_RST_I3C2        68
#define XR_PERI_RST_I3C3        69
#define XR_PERI_RST_I3C4        70

#define PERI_SEC_OFFSET             128
#define XR_PERI_PRST_I2C10          (PERI_SEC_OFFSET + 0)
#define XR_PERI_RST_I2C10           (PERI_SEC_OFFSET + 1)
#define XR_PERI_PRST_I3C1           (PERI_SEC_OFFSET + 2)
#define XR_PERI_RST_I3C1            (PERI_SEC_OFFSET + 3)
#define XR_PERI_RST_SPI0            (PERI_SEC_OFFSET + 4)
#define XR_PERI_RST_SPI1_DMA        (PERI_SEC_OFFSET + 5)
#define XR_PERI_RST_SPI7            (PERI_SEC_OFFSET + 6)
#define XR_PERI_RST_QSPI9           (PERI_SEC_OFFSET + 7)

#define XR_LPIS_PRST_I2C28      0
#define XR_LPIS_PRST_I2C29      1
#define XR_LPIS_RST_I2C28       2
#define XR_LPIS_RST_I2C29       3
#define XR_LPIS_RST_UART12      4

#define XR_LMS_RST_RTC1      0
#define XR_LMS_PRST_RTC1     1
#define XR_LMS_PRST_TIMER2   2
#define XR_LMS_RST_TIMER60   3
#define XR_LMS_PRST_SPI12    4
#define XR_LMS_PRST_SPI14    5
#define XR_LMS_RST_I3C5      6
#define XR_LMS_RST_I3C6      7

#define LMS_SEC_OFFSET              12
#define XR_LMS_PRST_SPI10           (LMS_SEC_OFFSET + 0)
#define XR_LMS_PRST_SPI11           (LMS_SEC_OFFSET + 1)
#define XR_LMS_PRST_SPI15_DMA       (LMS_SEC_OFFSET + 2)
#define XR_LMS_PRST_SPI16_DMA       (LMS_SEC_OFFSET + 3)
#define XR_LMS_RST_SPI10            (LMS_SEC_OFFSET + 4)
#define XR_LMS_RST_SPI11            (LMS_SEC_OFFSET + 5)
#define XR_LMS_RST_SPI15_DMA        (LMS_SEC_OFFSET + 6)
#define XR_LMS_RST_SPI16_DMA        (LMS_SEC_OFFSET + 7)
#define XR_LMS_RST_I3C7             (LMS_SEC_OFFSET + 8)
#define XR_LMS_RST_I3C8             (LMS_SEC_OFFSET + 9)

#define XR_HSS2_PRST_TBU      0
#define XR_HSS2_PRST_SUBETH   1
#define XR_HSS2_PRST_SCTRL    2
#define XR_HSS2_PRST_XGMAC    3
#define XR_HSS2_PRST_PHY5     4
#define XR_HSS2_PRST_XPCS     5

#endif
