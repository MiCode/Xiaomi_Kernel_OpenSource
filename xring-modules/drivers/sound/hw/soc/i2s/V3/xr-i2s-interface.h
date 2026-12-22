/* SPDX-License-Identifier: GPL-2.0-only
 *
 * Copyright (C) 2023 XiaoMi, Inc.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */

#ifndef XR_I2S_INTERFACE_
#define XR_I2S_INTERFACE_

#include <linux/types.h>
#include <linux/slab.h>

#include <dt-bindings/xring/platform-specific/fcm_acpu_address_map.h>
#include <dt-bindings/xring/platform-specific/peri_crg.h>


#define AUD_DRV_LOG(fmt, args...) \
	pr_info("[I][aud][drv]:%s: "fmt"\n", __func__, ##args)

/****************************************************************************************************
 *DSP IIS Definitions
 ****************************************************************************************************/
/* DSP IIS register list*/

#define DSP_IIS_IIS_ENA                 (0x00)
#define DSP_IIS_RX_ENA                  (0x04)
#define DSP_IIS_TX_ENA                  (0x08)
#define DSP_IIS_CLK_ENA                 (0x0C)
#define DSP_IIS_CLK_CFG                 (0x10)
#define DSP_IIS_RX_FIFO_RESET           (0x14)
#define DSP_IIS_TX_FIFO_RESET           (0x18)
#define DSP_IIS_STS                     (0x1C)

#define LEFT_RECV_BUFFER(x)             (0x20 + 0x40*x)
#define LEFT_TRAN_HOLD(x)               (0x20 + 0x40*x)
#define RIGHT_TRAN_HOLD(x)              (0x24 + 0x40*x)
#define SPEC_RIGHT_TRAN_HOLD(x)         (0x24 + 0x40*x)
#define RECV_ENABLE(x)                  (0x28 + 0x40*x)
#define TRAN_ENABLE(x)                  (0x2c + 0x40*x)
#define RECV_CONFIG(x)                  (0x30 + 0x40*x)
#define TRAN_CONFIG(x)                  (0x34 + 0x40*x)
#define IIS_ISR_STA(x)                  (0x38 + 0x40*x)
#define IIS_ISR_MASK(x)                 (0x3c + 0x40*x)
#define IIS_RECV_OVERRUN(x)             (0x40 + 0x40*x)
#define IIS_TRAN_OVERRUN(x)             (0x44 + 0x40*x)
#define IIS_RECV_FIFO_CONFIG(x)         (0x48 + 0x40*x)
#define IIS_TRAN_FIFO_CONFIG(x)         (0x4c + 0x40*x)
#define IIS_RECV_FIFO_FLUSH(x)          (0x50 + 0x40*x)
#define IIS_TRAN_FIFO_FLUSH(x)          (0x54 + 0x40*x)

#define DSP_IIS_LEFT_RX_CHN0_FIFO       (0x20)
#define DSP_IIS_LEFT_TX_CHN0_FIFO       (0x20)
#define DSP_IIS_RIGHT_RX_CHN0_FIFO      (0x24)
#define DSP_IIS_RIGHT_TX_CHN0_FIFO      (0x24)
#define DSP_IIS_RX_ENABLE_CHN0          (0x28)
#define DSP_IIS_TX_ENABLE_CHN0          (0x2C)
#define DSP_IIS_RX_CFG_CHN0             (0x30)
#define DSP_IIS_TX_CFG_CHN0             (0x34)
#define DSP_IIS_INT_STA_CHN0            (0x38)
#define DSP_IIS_ISR_MSK_CHN0            (0x3C)
#define DSP_IIS_RX_OVERRUN_CHN0         (0x40)
#define DSP_IIS_TX_OVERRUN_CHN0         (0x44)
#define DSP_IIS_RX_FIFO_CFG_CHN0        (0x48)
#define DSP_IIS_TX_FIFO_CFG_CHN0        (0x4C)
#define DSP_IIS_RX_FIFO_FLUSH_CHN0      (0x50)
#define DSP_IIS_TX_FIFO_FLUSH_CHN0      (0x54)

#define DSP_IIS_LEFT_RX_CHN1_FIFO       (0x60)
#define DSP_IIS_LEFT_TX_CHN1_FIFO       (0x60)
#define DSP_IIS_RIGHT_RX_CHN1_FIFO      (0x64)
#define DSP_IIS_RIGHT_TX_CHN1_FIFO      (0x64)
#define DSP_IIS_RX_ENABLE_CHN1          (0x68)
#define DSP_IIS_TX_ENABLE_CHN1          (0x6C)
#define DSP_IIS_RX_CFG_CHN1             (0x70)
#define DSP_IIS_TX_CFG_CHN1             (0x74)
#define DSP_IIS_INT_STA_CHN1            (0x78)
#define DSP_IIS_ISR_MSK_CHN1            (0x7C)
#define DSP_IIS_RX_OVERRUN_CHN1         (0x80)
#define DSP_IIS_TX_OVERRUN_CHN1         (0x84)
#define DSP_IIS_RX_FIFO_CFG_CHN1        (0x88)
#define DSP_IIS_TX_FIFO_CFG_CHN1        (0x8C)
#define DSP_IIS_RX_FIFO_FLUSH_CHN1      (0x90)
#define DSP_IIS_TX_FIFO_FLUSH_CHN1      (0x94)

#define DSP_IIS_LEFT_RX_CHN2_FIFO       (0xA0)
#define DSP_IIS_LEFT_TX_CHN2_FIFO       (0xA0)
#define DSP_IIS_RIGHT_RX_CHN2_FIFO      (0xA4)
#define DSP_IIS_RIGHT_TX_CHN2_FIFO      (0xA4)
//#define DSP_IIS_RX_ENABLE_CHN2          (0xA8)
#define DSP_IIS_TX_ENABLE_CHN2          (0xAC)
//#define DSP_IIS_RX_CFG_CHN2             (0xB0)
#define DSP_IIS_TX_CFG_CHN2             (0xB4)
#define DSP_IIS_INT_STA_CHN2            (0xB8)
#define DSP_IIS_ISR_MSK_CHN2            (0xBC)
//#define DSP_IIS_RX_OVERRUN_CHN2         (0xC0)
#define DSP_IIS_TX_OVERRUN_CHN2         (0xC4)
//#define DSP_IIS_RX_FIFO_CFG_CHN2        (0xC8)
#define DSP_IIS_TX_FIFO_CFG_CHN2        (0xCC)
//#define DSP_IIS_RX_FIFO_FLUSH_CHN2      (0xD0)
#define DSP_IIS_TX_FIFO_FLUSH_CHN2      (0xD4)

#define DSP_IIS_LEFT_RX_CHN3_FIFO       (0xE0)
#define DSP_IIS_LEFT_TX_CHN3_FIFO       (0xE0)
#define DSP_IIS_RIGHT_RX_CHN3_FIFO      (0xE4)
#define DSP_IIS_RIGHT_TX_CHN3_FIFO      (0xE4)
//#define DSP_IIS_RX_ENABLE_CHN3          (0xE8)
#define DSP_IIS_TX_ENABLE_CHN3          (0xEC)
//#define DSP_IIS_RX_CFG_CHN3             (0xF0)
#define DSP_IIS_TX_CFG_CHN3             (0xF4)
#define DSP_IIS_INT_STA_CHN3            (0xF8)
#define DSP_IIS_ISR_MSK_CHN3            (0xFC)
//#define DSP_IIS_RX_OVERRUN_CHN3         (0x100)
#define DSP_IIS_TX_OVERRUN_CHN3         (0x104)
//#define DSP_IIS_RX_FIFO_CFG_CHN3        (0x108)
#define DSP_IIS_TX_FIFO_CFG_CHN3        (0x10C)
//#define DSP_IIS_RX_FIFO_FLUSH_CHN3      (0x110)
#define DSP_IIS_TX_FIFO_FLUSH_CHN3      (0x114)

#define DSP_IIS_RX_FIFO                 (0x1C0)
#define DSP_IIS_RX_FIFO_RST             (0x1C4)
#define DSP_IIS_TX_FIFO                 (0x1C8)
#define DSP_IIS_TX_FIFO_RST             (0x1CC)
#define DSP_IIS_COMP_PARAM2             (0x1F0)
#define DSP_IIS_COMP_PARAM1             (0x1F4)
#define DSP_IIS_COMP_VERSION            (0x1F8)    //0x3131322a
#define DSP_IIS_COMP_TYPE               (0x1FC)    //0x445701a0
#define DSP_IIS_DMA_CONTROL             (0x200)

//#define DSP_IIS_RX_SLOT0_BUFF           (0x224)
//#define DSP_IIS_TX_SLOT0_BUFF           (0x224)
//#define DSP_IIS_RX_SLOT1_BUFF           (0x228)
//#define DSP_IIS_TX_SLOT1_BUFF           (0x228)
//#define DSP_IIS_RX_SLOT2_BUFF           (0x22C)
//#define DSP_IIS_TX_SLOT2_BUFF           (0x22C)
//#define DSP_IIS_RX_SLOT3_BUFF           (0x230)
//#define DSP_IIS_TX_SLOT3_BUFF           (0x230)
//#define DSP_IIS_RX_SLOT4_BUFF           (0x234)
//#define DSP_IIS_TX_SLOT4_BUFF           (0x234)
//#define DSP_IIS_RX_SLOT5_BUFF           (0x238)
//#define DSP_IIS_TX_SLOT5_BUFF           (0x238)
//#define DSP_IIS_RX_SLOT6_BUFF           (0x23C)
//#define DSP_IIS_TX_SLOT6_BUFF           (0x23C)
//#define DSP_IIS_RX_SLOT7_BUFF           (0x240)
//#define DSP_IIS_TX_SLOT7_BUFF           (0x240)
//#define DSP_IIS_RX_SLOT8_BUFF           (0x244)
//#define DSP_IIS_TX_SLOT8_BUFF           (0x244)
//#define DSP_IIS_RX_SLOT9_BUFF           (0x248)
//#define DSP_IIS_TX_SLOT9_BUFF           (0x248)
//#define DSP_IIS_RX_SLOT10_BUFF          (0x24C)
//#define DSP_IIS_TX_SLOT10_BUFF          (0x24C)
//#define DSP_IIS_RX_SLOT11_BUFF          (0x250)
//#define DSP_IIS_TX_SLOT11_BUFF          (0x250)
//#define DSP_IIS_RX_SLOT12_BUFF          (0x254)
//#define DSP_IIS_TX_SLOT12_BUFF          (0x254)
//#define DSP_IIS_RX_SLOT13_BUFF          (0x258)
//#define DSP_IIS_TX_SLOT13_BUFF          (0x258)
//#define DSP_IIS_RX_SLOT14_BUFF          (0x25C)
//#define DSP_IIS_TX_SLOT14_BUFF          (0x25C)
//#define DSP_IIS_RX_SLOT15_BUFF          (0x260)
//#define DSP_IIS_TX_SLOT15_BUFF          (0x260)
#define DSP_IIS_TDM_CFG                 (0x2AC)    //diff F1
#define DSP_IIS_RX_SLOT_EN_0            (0x2B0)    //diff F1
#define DSP_IIS_RX_SLOT_EN_1            (0x2B4)    //diff F1
#define DSP_IIS_TX_SLOT_EN_0            (0x2C0)    //diff F1
#define DSP_IIS_TX_SLOT_EN_1            (0x2C4)    //diff F1
#define DSP_IIS_TX_SLOT_EN_2            (0x2C8)    //diff F1
#define DSP_IIS_TX_SLOT_EN_3            (0x2CC)    //diff F1
#define DSP_IIS_TX_EM_STATUS_0          (0x2D0)    //diff F1
#define DSP_IIS_TX_EM_STATUS_1          (0x2D4)    //diff F1
#define DSP_IIS_TX_EM_STATUS_2          (0x2D8)    //diff F1
#define DSP_IIS_TX_EM_STATUS_3          (0x2DC)    //diff F1

/*DSP_IIS_IIS_ENA 0x0*/
#define DSP_IIS_IEN                     (0)                         //width:1
#define DSP_IIS_INTF_TYPE               (1)                         //width:3    diff F1,0:IIS standard 1:TMD 2:IIS left justified 3:IIS right justified
#define DSP_IIS_TDM_SLOTS               (8)                         //width:5    diff F1, from 16slot to 32slot,4bit to 5bitwidth
#define DSP_IIS_MASTER_MODE_REG         (15)                        //width:1    0X0:SLAVE 0X1:MASTER
#define DSP_IIS_SD_ENDIAN               (16)                        //width:1    diff F1, new, 0:MSB 1:LSB

/*DSP_IIS_RX_ENA 0x4*/
#define DSP_IIS_RXEN                    (0)                         //width:1

/*DSP_IIS_TX_ENA 0x8*/
#define DSP_IIS_TXEN                    (0)                         //width:1

/*DSP_IIS_CLK_ENA 0xc*/
#define DSP_IIS_CLKEN                   (0)                         //width:1

/*DSP_IIS_CLK_CFG 0x10*/
#define DSP_IIS_SCLKG                   (0)                         //width:3    diff F1 0:4-> 0:5, 0:gating disable 1:gating after 12 sclk 2:16 3:20 4:24 5:32
#define DSP_IIS_WSS                     (3)                         //width:3    diff F1,2bit to 3bit,0:16 1:24 2:32 3:64 4:128 5:256
#define DSP_TDM_SLOT_LENGTH             (8)                         //width:3    diff F1,new, 0:12 1:16 2:20 3:24 4:32

/*DSP_IIS_RX_FIFO_RESET 0x14*/
#define DSP_IIS_RXFFR                   (0)                         //width:1

/*DSP_IIS_TX_FIFO_RESET 0x18*/
#define DSP_IIS_TXFFR                   (0)                         //width:1

/*DSP_IIS_STS 0x1C*/
#define DSP_IIS_TFE                     (0)                         //width:1    tx fifo real empty status

/*DSP_IIS_RX_ENABLE_CHN0 0x28*/
#define DSP_IIS_RXCHEN0                 (0)                         //width:1    diff F1

/*DSP_IIS_TX_ENABLE_CHN0 0x2C*/
#define DSP_IIS_TXCHEN0                 (0)                         //width:1    diff F1

/*DSP_IIS_RX_CFG_CHN0 0x30*/
#define DSP_IIS_RX_WLEN_CHN0            (0)                         //width:3    diff F1

/*DSP_IIS_TX_CFG_CHN0 0x34*/
#define DSP_IIS_TX_WLEN_CHN0            (0)                         //width:3    diff F1

/*DSP_IIS_INT_STA_CHN0 0x38*/
#define DSP_IIS_RX_AF_STS_CHN0             (0)                      //width:1    diff F1
#define DSP_IIS_RX_FULL_OVERRUN_STS_CHN0   (1)                      //width:1    diff F1
#define DSP_IIS_TX_AE_STS_CHN0             (4)                      //width:1    diff F1
#define DSP_IIS_TX_EMPTY_OVERRUN_STS_CHN0  (5)                      //width:1    diff F1
#define DSP_IIS_TX_EMPTY_UNDERRUN_STS_CHN0 (6)                      //width:1    diff F1

/*DSP_IIS_ISR_MSK_CHN0 0x3C*/
#define DSP_IIS_RX_FULL_MASK_CHN0       (0)                         //width:1    diff F1
#define DSP_IIS_RX_OVERRUN_MASK_CHN0    (1)                         //width:1    diff F1
#define DSP_IIS_TX_EMPTY_MASK_CHN0      (4)                         //width:1    diff F1
#define DSP_IIS_TX_OVERRUN_MASK_CHN0    (5)                         //width:1    diff F1
#define DSP_IIS_TX_UNDERRUN_MASK_CHN0   (6)                         //width:1    diff F1

/*DSP_IIS_RX_OVERRUN_CHN0 0x40*/
#define DSP_IIS_RX_OVERRUN_STS_CHN0     (0)                         //width:1    diff F1
#define DSP_IIS_RX_BIT_CLR_INT_CHN0     (0)                         //width:1    diff F1

/*DSP_IIS_TX_OVERRUN_CHN0 0x44*/
#define DSP_IIS_TX_OVERRUN_STS_CHN0     (0)                         //width:1    diff F1
#define DSP_IIS_TX_BIT_CLR_INT_CHN0     (0)                         //width:1    diff F1


/*DSP_IIS_RX_FIFO_CFG_CHN0 0x48*/
#define DSP_IIS_RXCHET_CHN0             (0)                         //width:14   diff F1 width 4->14

/*DSP_IIS_TX_FIFO_CFG_CHN0 0x4C*/
#define DSP_IIS_TXCHET_CHN0             (0)                         //width:14   diff F1 width 4->14

/*DSP_IIS_RX_FIFO_FLUSH_CHN0 0x50*/
#define DSP_IIS_RX_FIFO_FLUSH_CHN0_BIT  (0)                         //width:1    diff F1

/*DSP_IIS_TX_FIFO_FLUSH_CHN0 0x54*/
#define DSP_IIS_TX_FIFO_FLUSH_CHN0_BIT  (0)                         //width:1    diff F1

/*DSP_IIS_RX_ENABLE_CHN1 0x68*/
#define DSP_IIS_RXCHEN1                 (0)                         //width:1    diff F1

/*DSP_IIS_TX_ENABLE_CHN1 0x6C*/
#define DSP_IIS_TXCHEN1                 (0)                         //width:1    diff F1

/*DSP_IIS_RX_CFG_CHN1 0x70*/
#define DSP_IIS_RX_WLEN_CHN1            (0)                         //width:3    diff F1

/*DSP_IIS_TX_CFG_CHN1 0x74*/
#define DSP_IIS_TX_WLEN_CHN1            (0)                         //width:3    diff F1

/*DSP_INT_STS_CHN1 0x78*/
#define DSP_IIS_RX_AF_STS_CHN1             (0)                      //width:1    diff F1
#define DSP_IIS_RX_FULL_OVERRUN_STS_CHN1   (1)                      //width:1    diff F1
#define DSP_IIS_TX_AE_STS_CHN1             (4)                      //width:1    diff F1
#define DSP_IIS_TX_EMPTY_OVERRUN_STS_CHN1  (5)                      //width:1    diff F1
#define DSP_IIS_TX_EMPTY_UNDERRUN_STS_CHN1 (6)                      //width:1    diff F1

/*DSP_IIS_ISR_MSK_CHN1 0x7C*/
#define DSP_IIS_RX_FULL_MASK_CHN1       (0)                         //width:1    diff F1
#define DSP_IIS_RX_OVERRUN_MASK_CHN1    (1)                         //width:1    diff F1
#define DSP_IIS_TX_EMPTY_MASK_CHN1      (4)                         //width:1    diff F1
#define DSP_IIS_TX_OVERRUN_MASK_CHN1    (5)                         //width:1    diff F1
#define DSP_IIS_TX_UNDERRUN_MASK_CHN1   (6)                         //width:1    diff F1

/*DSP_IIS_RX_OVERRUN_CHN1 0x80*/
#define DSP_IIS_RX_OVERRUN_STS_CHN1     (0)                         //width:1    diff F1
#define DSP_IIS_RX_BIT_CLR_INT_CHN1     (0)                         //width:1    diff F1

/*DSP_IIS_TX_OVERRUN_CHN1 0x84*/
#define DSP_IIS_TX_OVERRUN_STS_CHN1     (0)                         //width:1    diff F1
#define DSP_IIS_TX_BIT_CLR_INT_CHN1     (0)                         //width:1    diff F1

/*DSP_IIS_RX_FIFO_CFG_CHN1 0x88*/
#define DSP_IIS_RXCHET_CHN1             (0)                         //width:14   diff F1 width 4->14

/*DSP_IIS_TX_FIFO_CFG_CHN1 0x8C*/
#define DSP_IIS_TXCHET_CHN1             (0)                         //width:14   diff F1 width 4->14

/*DSP_IIS_RX_FIFO_FLUSH_CHN1 0x90*/
#define DSP_IIS_RX_FIFO_FLUSH_CHN1_BIT  (0)                         //width:14   diff F1

/*DSP_IIS_TX_FIFO_FLUSH_CHN1 0x94*/
#define DSP_IIS_TX_FIFO_FLUSH_CHN1_BIT  (0)                         //width:14   diff F1

/*DSP_IIS_TX_ENABLE_CHN2 0xAC*/
#define DSP_IIS_TXCHEN2                 (0)                         //width:1    diff F1

/*DSP_IIS_TX_CFG_CHN2 0xB4*/
#define DSP_IIS_TX_WLEN_CHN2            (0)                         //width:3    diff F1

/*DSP_INT_STS_CHN2 0xB8*/
#define DSP_IIS_TX_AE_STS_CHN2             (4)                      //width:1    diff F1
#define DSP_IIS_TX_EMPTY_OVERRUN_STS_CHN2  (5)                      //width:1    diff F1
#define DSP_IIS_TX_EMPTY_UNDERRUN_STS_CHN2 (6)                      //width:1    diff F1

/*DSP_IIS_ISR_MSK_CHN2 0xBC*/
#define DSP_IIS_RX_FULL_MASK_CHN2       (0)                         //width:1    diff F1
#define DSP_IIS_RX_OVERRUN_MASK_CHN2    (1)                         //width:1    diff F1
#define DSP_IIS_TX_EMPTY_MASK_CHN2      (4)                         //width:1    diff F1
#define DSP_IIS_TX_OVERRUN_MASK_CHN2    (5)                         //width:1    diff F1
#define DSP_IIS_TX_UNDERRUN_MASK_CHN2   (6)                         //width:1    diff F1

/*DSP_IIS_TX_OVERRUN_CHN2 0xC4*/
#define DSP_IIS_TX_OVERRUN_STS_CHN2     (0)                         //width:1    diff F1
#define DSP_IIS_TX_BIT_CLR_INT_CHN2     (0)                         //width:1    diff F1

/*DSP_IIS_TX_FIFO_CFG_CHN2 0xCC*/
#define DSP_IIS_TXCHET_CHN2             (0)                         //width:14   diff F1 width 4->14

/*DSP_IIS_TX_FIFO_FLUSH_CHN2 0xD4*/
#define DSP_IIS_TX_FIFO_FLUSH_CHN2_BIT  (0)                         //width:14

/*DSP_IIS_TX_ENABLE_CHN3 0xEC*/
#define DSP_IIS_TXCHEN3                 (0)                         //width:1    diff F1

/*DSP_IIS_TX_CFG_CHN3 0xF4*/
#define DSP_IIS_TX_WLEN_CHN3            (0)                         //width:3    diff F1

/*DSP_INT_STS_CHN3 0xF8*/
#define DSP_IIS_TX_AE_STS_CHN3             (4)                      //width:1    diff F1
#define DSP_IIS_TX_EMPTY_OVERRUN_STS_CHN3  (5)                      //width:1    diff F1
#define DSP_IIS_TX_EMPTY_UNDERRUN_STS_CHN3 (6)                      //width:1    diff F1

/*DSP_IIS_ISR_MSK_CHN3 0xFC*/
#define DSP_IIS_RX_FULL_MASK_CHN3       (0)                         //width:1    diff F1
#define DSP_IIS_RX_OVERRUN_MASK_CHN3    (1)                         //width:1    diff F1
#define DSP_IIS_TX_EMPTY_MASK_CHN3      (4)                         //width:1    diff F1
#define DSP_IIS_TX_OVERRUN_MASK_CHN3    (5)                         //width:1    diff F1
#define DSP_IIS_TX_UNDERRUN_MASK_CHN3   (6)                         //width:1    diff F1

/*DSP_IIS_TX_OVERRUN_CHN3 0x104*/
#define DSP_IIS_TX_OVERRUN_STS_CHN3     (0)                         //width:1    diff F1
#define DSP_IIS_TX_BIT_CLR_INT_CHN3     (0)                         //width:1    diff F1

/*DSP_IIS_TX_FIFO_CFG_CHN3 0x10C*/
#define DSP_IIS_TXCHET_CHN3             (0)                         //width:14   diff F1 width 4->14

/*DSP_IIS_TX_FIFO_FLUSH_CHN3 0x114*/
#define DSP_IIS_TX_FIFO_FLUSH_CHN3_BIT  (0)                         //width:14

/*DSP_IIS_RX_FIFO_RST 0x1C4*/
#define DSP_IIS_RST_RX_FIFO             (0)                         //width:1

/*DSP_IIS_TX_FIFO_RST 0x1CC*/
#define DSP_IIS_RST_TX_FIFO             (0)                         //width:1

/*DSP_IIS_COMP_PARAM2 0x1F0*/
#define DSP_IIS_RX_WORDSIZE_0           (0)                         //width: 3
#define DSP_IIS_RX_WORDSIZE_1           (3)                         //width: 3
#define DSP_IIS_RX_WORDSIZE_2           (7)                         //width: 3
#define DSP_IIS_RX_WORDSIZE_3           (10)                        //width: 3

/*DSP_IIS_COMP_PARAM1 0x1F4*/
#define DSP_IIS_DATA_WIDTH              (0)                         //width: 2
#define DSP_IIS_FIFO_DEPTH_GLOBAL       (2)                         //width: 2
#define DSP_IIS_MODE_EN                 (4)                         //width: 1
#define DSP_IIS_TRANSMITTER_BLOCK       (5)                         //width: 1
#define DSP_IIS_RECEIVE_BLOCK           (6)                         //width: 1
#define DSP_IIS_RX_CHANNELS             (7)                         //width: 2
#define DSP_IIS_TX_CHANNELS             (9)                         //width: 2
#define DSP_IIS_FIFO_DEPTH_GLOBAL_2     (11)                        //width: 4    diff F1
#define DSP_IIS_TX_WORDSIZE_0           (16)                        //width: 3
#define DSP_IIS_TX_WORDSIZE_1           (19)                        //width: 3
#define DSP_IIS_TX_WORDSIZE_2           (22)                        //width: 3
#define DSP_IIS_TX_WORDSIZE_3           (25)                        //width: 3
#define DSP_IIS_OP_MODE_EN              (28)                        //width: 2    diff F1

/*DSP_IIS_DMA_CONTROL 0x200*/
#define DSP_IIS_RSVD_DMAEN_RXCH_0       (0)                         //width: 1
#define DSP_IIS_RSVD_DMAEN_RXCH_1       (1)                         //width: 1
#define DSP_IIS_RSVD_DMAEN_RXCH_2       (2)                         //width: 1
#define DSP_IIS_RSVD_DMAEN_RXCH_3       (3)                         //width: 1
#define DSP_IIS_RSVD_DMAEN_TXCH_0       (8)                         //width: 1
#define DSP_IIS_RSVD_DMAEN_TXCH_1       (9)                         //width: 1
#define DSP_IIS_RSVD_DMAEN_TXCH_2       (10)                        //width: 1
#define DSP_IIS_RSVD_DMAEN_TXCH_3       (11)                        //width: 1
#define DSP_IIS_DMAEN_RXBLOCK           (16)                        //width: 1
#define DSP_IIS_DMAEN_TXBLOCK           (17)                        //width: 1

/*DSP_IIS_TDM_CFG 0x2AC*/
#define DSP_IIS_TDM_FRAME_OFF           (0)                         //width: 5    diff F1
#define DSP_IIS_TDM_FRAME_OFF_RX        (8)                         //width: 5    diff F1
#define DSP_IIS_TDM_FRAME_OFF_SEL       (15)                        //width: 1    diff F1 default 1:FRAME_OFF_RX

/*DSP_IIS_RX_SLOT_EN_0 0x2B0*/
#define DSP_IIS_RXSLOT0_EN_0            (0)                         //width: 1
#define DSP_IIS_RXSLOT1_EN_0            (1)                         //width: 1
#define DSP_IIS_RXSLOT2_EN_0            (2)                         //width: 1
#define DSP_IIS_RXSLOT3_EN_0            (3)                         //width: 1
#define DSP_IIS_RXSLOT4_EN_0            (4)                         //width: 1
#define DSP_IIS_RXSLOT5_EN_0            (5)                         //width: 1
#define DSP_IIS_RXSLOT6_EN_0            (6)                         //width: 1
#define DSP_IIS_RXSLOT7_EN_0            (7)                         //width: 1
#define DSP_IIS_RXSLOT8_EN_0            (8)                         //width: 1
#define DSP_IIS_RXSLOT9_EN_0            (9)                         //width: 1
#define DSP_IIS_RXSLOT10_EN_0           (10)                        //width: 1
#define DSP_IIS_RXSLOT11_EN_0           (11)                        //width: 1
#define DSP_IIS_RXSLOT12_EN_0           (12)                        //width: 1
#define DSP_IIS_RXSLOT13_EN_0           (13)                        //width: 1
#define DSP_IIS_RXSLOT14_EN_0           (14)                        //width: 1
#define DSP_IIS_RXSLOT15_EN_0           (15)                        //width: 1

/*DSP_IIS_RX_SLOT_EN_1 0x2B4*/
#define DSP_IIS_RXSLOT0_EN_1            (0)                         //width: 1
#define DSP_IIS_RXSLOT1_EN_1            (1)                         //width: 1
#define DSP_IIS_RXSLOT2_EN_1            (2)                         //width: 1
#define DSP_IIS_RXSLOT3_EN_1            (3)                         //width: 1
#define DSP_IIS_RXSLOT4_EN_1            (4)                         //width: 1
#define DSP_IIS_RXSLOT5_EN_1            (5)                         //width: 1
#define DSP_IIS_RXSLOT6_EN_1            (6)                         //width: 1
#define DSP_IIS_RXSLOT7_EN_1            (7)                         //width: 1
#define DSP_IIS_RXSLOT8_EN_1            (8)                         //width: 1
#define DSP_IIS_RXSLOT9_EN_1            (9)                         //width: 1
#define DSP_IIS_RXSLOT10_EN_1           (10)                        //width: 1
#define DSP_IIS_RXSLOT11_EN_1           (11)                        //width: 1
#define DSP_IIS_RXSLOT12_EN_1           (12)                        //width: 1
#define DSP_IIS_RXSLOT13_EN_1           (13)                        //width: 1
#define DSP_IIS_RXSLOT14_EN_1           (14)                        //width: 1
#define DSP_IIS_RXSLOT15_EN_1           (15)                        //width: 1

/*DSP_IIS_TX_SLOT_EN_0 0x2C0*/
#define DSP_IIS_TXSLOT0_EN_0            (0)                         //width: 1
#define DSP_IIS_TXSLOT1_EN_0            (1)                         //width: 1
#define DSP_IIS_TXSLOT2_EN_0            (2)                         //width: 1
#define DSP_IIS_TXSLOT3_EN_0            (3)                         //width: 1
#define DSP_IIS_TXSLOT4_EN_0            (4)                         //width: 1
#define DSP_IIS_TXSLOT5_EN_0            (5)                         //width: 1
#define DSP_IIS_TXSLOT6_EN_0            (6)                         //width: 1
#define DSP_IIS_TXSLOT7_EN_0            (7)                         //width: 1
#define DSP_IIS_TXSLOT8_EN_0            (8)                         //width: 1
#define DSP_IIS_TXSLOT9_EN_0            (9)                         //width: 1
#define DSP_IIS_TXSLOT10_EN_0           (10)                        //width: 1
#define DSP_IIS_TXSLOT11_EN_0           (11)                        //width: 1
#define DSP_IIS_TXSLOT12_EN_0           (12)                        //width: 1
#define DSP_IIS_TXSLOT13_EN_0           (13)                        //width: 1
#define DSP_IIS_TXSLOT14_EN_0           (14)                        //width: 1
#define DSP_IIS_TXSLOT15_EN_0           (15)                        //width: 1

/*DSP_IIS_TX_SLOT_EN_1 0x2C4*/
#define DSP_IIS_TXSLOT0_EN_1            (0)                         //width: 1
#define DSP_IIS_TXSLOT1_EN_1            (1)                         //width: 1
#define DSP_IIS_TXSLOT2_EN_1            (2)                         //width: 1
#define DSP_IIS_TXSLOT3_EN_1            (3)                         //width: 1
#define DSP_IIS_TXSLOT4_EN_1            (4)                         //width: 1
#define DSP_IIS_TXSLOT5_EN_1            (5)                         //width: 1
#define DSP_IIS_TXSLOT6_EN_1            (6)                         //width: 1
#define DSP_IIS_TXSLOT7_EN_1            (7)                         //width: 1
#define DSP_IIS_TXSLOT8_EN_1            (8)                         //width: 1
#define DSP_IIS_TXSLOT9_EN_1            (9)                         //width: 1
#define DSP_IIS_TXSLOT10_EN_1           (10)                        //width: 1
#define DSP_IIS_TXSLOT11_EN_1           (11)                        //width: 1
#define DSP_IIS_TXSLOT12_EN_1           (12)                        //width: 1
#define DSP_IIS_TXSLOT13_EN_1           (13)                        //width: 1
#define DSP_IIS_TXSLOT14_EN_1           (14)                        //width: 1
#define DSP_IIS_TXSLOT15_EN_1           (15)                        //width: 1

/*DSP_IIS_TX_SLOT_EN_2 0x2C8*/
#define DSP_IIS_TXSLOT0_EN_2            (0)                         //width: 1
#define DSP_IIS_TXSLOT1_EN_2            (1)                         //width: 1
#define DSP_IIS_TXSLOT2_EN_2            (2)                         //width: 1
#define DSP_IIS_TXSLOT3_EN_2            (3)                         //width: 1
#define DSP_IIS_TXSLOT4_EN_2            (4)                         //width: 1
#define DSP_IIS_TXSLOT5_EN_2            (5)                         //width: 1
#define DSP_IIS_TXSLOT6_EN_2            (6)                         //width: 1
#define DSP_IIS_TXSLOT7_EN_2            (7)                         //width: 1
#define DSP_IIS_TXSLOT8_EN_2            (8)                         //width: 1
#define DSP_IIS_TXSLOT9_EN_2            (9)                         //width: 1
#define DSP_IIS_TXSLOT10_EN_2           (10)                        //width: 1
#define DSP_IIS_TXSLOT11_EN_2           (11)                        //width: 1
#define DSP_IIS_TXSLOT12_EN_2           (12)                        //width: 1
#define DSP_IIS_TXSLOT13_EN_2           (13)                        //width: 1
#define DSP_IIS_TXSLOT14_EN_2           (14)                        //width: 1
#define DSP_IIS_TXSLOT15_EN_2           (15)                        //width: 1

/*DSP_IIS_TX_SLOT_EN_3 0x2CC*/
#define DSP_IIS_TXSLOT0_EN_3            (0)                         //width: 1
#define DSP_IIS_TXSLOT1_EN_3            (1)                         //width: 1
#define DSP_IIS_TXSLOT2_EN_3            (2)                         //width: 1
#define DSP_IIS_TXSLOT3_EN_3            (3)                         //width: 1
#define DSP_IIS_TXSLOT4_EN_3            (4)                         //width: 1
#define DSP_IIS_TXSLOT5_EN_3            (5)                         //width: 1
#define DSP_IIS_TXSLOT6_EN_3            (6)                         //width: 1
#define DSP_IIS_TXSLOT7_EN_3            (7)                         //width: 1
#define DSP_IIS_TXSLOT8_EN_3            (8)                         //width: 1
#define DSP_IIS_TXSLOT9_EN_3            (9)                         //width: 1
#define DSP_IIS_TXSLOT10_EN_3           (10)                        //width: 1
#define DSP_IIS_TXSLOT11_EN_3           (11)                        //width: 1
#define DSP_IIS_TXSLOT12_EN_3           (12)                        //width: 1
#define DSP_IIS_TXSLOT13_EN_3           (13)                        //width: 1
#define DSP_IIS_TXSLOT14_EN_3           (14)                        //width: 1
#define DSP_IIS_TXSLOT15_EN_3           (15)                        //width: 1

/****************************************************************************************************
 *DSP IIS CONTROL
 ****************************************************************************************************/

/* DSP wrap IIS register list*/
#define DSP_IIS_WORK_CTRL               (0x00 + 0x400)
#define DSP_FIFO0_WR_STATUS             (0x04 + 0x400)
#define DSP_FIFO0_RD_STATUS             (0x08 + 0x400)
#define DSP_FIFO0_WL                    (0x0C + 0x400)
#define DSP_FIFO0_CTRL                  (0x10 + 0x400)
#define DSP_FIFO0_INT_CTRL              (0x14 + 0x400)
#define DSP_FIFO1_WR_STATUS             (0x18 + 0x400)
#define DSP_FIFO1_RD_STATUS             (0x1C + 0x400)
#define DSP_FIFO1_WL                    (0x20 + 0x400)
#define DSP_FIFO1_CTRL                  (0x24 + 0x400)
#define DSP_FIFO1_INT_CTRL              (0x28 + 0x400)
#define DSP_IIS_DOP_CFG                 (0x2C + 0x400)
#define DSP_IIS_CLK_LP_EN               (0x30 + 0x400)
#define DSP_IIS_FIFO_LVL                (0x34 + 0x400)

/*IIS_WORK_CTRL 0x0*/
#define REG_IIS_TX_EN                   (0)                         //width: 1
#define REG_IIS_TX_DMA_HANDSHAKE_EN     (1)                         //width: 1
#define REG_IIS_RX_EN                   (2)                         //width: 1
#define REG_IIS_RX_DMA_HANDSHAKE_EN     (3)                         //width: 1
#define REG_IIS_TX_DMA_DATA_NUM         (8)                         //width: 8
#define REG_IIS_RX_DMA_DATA_NUM         (16)                        //width: 8

/*FIFO0_WR_STATUS 0x4*/
#define TX_FIFO0_WR_FULL_RO             (0)                         //width: 1
#define TX_FIFO0_WR_AL_FULL_RO          (1)                         //width: 1
#define TX_FIFO0_WR_ERROR_RO            (2)                         //width: 1
#define TX_FIFO0_WPTR_RO                (16)                        //width: 16

/*FIFO0_RD_STATUS 0x8*/
#define TX_FIFO0_RD_EMPTY_RO            (0)                         //width:1
#define TX_FIFO0_RD_AL_EMPTY_RO         (1)                         //widht:1
#define TX_FIFO0_RD_ERROR_RO            (2)                         //width:1
#define TX_FIFO0_RPTR_RO                (16)                        //width:16

/*FIFO0_WL 0xc*/
#define TX_FIFO0_FULL_WL                (0)                         //width:16
#define TX_FIFO0_EMPTY_WL               (16)                        //width:16

/*FIFO0_CTRL 0x10*/
#define TX_FIFO0_CLR                    (0)                         //width:1

/*FIFO0_INT_CTRL 0x14*/
#define TX_FIFO0_INTR_MASK              (0)                         //width:1
#define TX_FIFO0_FULL_INTR_MASK         (1)                         //width:1
#define TX_FIFO0_AL_FULL_INTR_MASK      (2)                         //width:1
#define TX_FIFO0_WR_ERROR_INTR_MASK     (3)                         //width:1
#define TX_FIFO0_EMPTY_INTR_MASK        (4)                         //width:1
#define TX_FIFO0_AL_EMPTY_INTR_MASK     (5)                         //width:1
#define TX_FIFO0_RD_ERROR_INTR_MASK     (6)                         //width:1

/*FIFO1_WR_STATUS 0x18*/
#define RX_FIFO1_WR_FULL_RO             (0)                         //width:1
#define RX_FIFO1_WR_AL_FULL_RO          (1)                         //width:1
#define RX_FIFO1_WR_ERROR_RO            (2)                         //width:1
#define RX_FIFO1_WPTR_RO                (16)                        //width:16

/*FIFO1_RD_STATUS 0x1C*/
#define RX_FIFO1_RD_EMPTY_RO            (0)                         //width:1
#define RX_FIFO1_RD_AL_EMPTY_RO         (1)                         //width:1
#define RX_FIFO1_RD_ERROR_RO            (2)                         //width:1
#define RX_FIFO1_RPTR_RO                (16)                        //width:16

/*FIFO1_WL 0x20*/
#define RX_FIFO1_FULL_WL                (0)                         //width:16
#define RX_FIFO1_EMPTY_WL               (16)                        //width:16

/*FIFO1_CTRL 0x24*/
#define RX_FIFO1_CLR                    (0)                         //width:0

/*FIFO1_INT_CTRL 0x28*/
#define RX_FIFO1_INTR_MASK              (0)                         //width:1
#define RX_FIFO1_FULL_INTR_MASK         (1)                         //width:1
#define RX_FIFO1_AL_FULL_INTR_MASK      (2)                         //width:1
#define RX_FIFO1_WR_ERROR_INTR_MASK     (3)                         //width:1
#define RX_FIFO1_EMPTY_INTR_MASK        (4)                         //width:1
#define RX_FIFO1_AL_EMPTY_INTR_MASK     (5)                         //width:1
#define RX_FIFO1_RD_ERROR_INTR_MASK     (6)                         //width:1

#define I2S_FIFO_THRESTHOLD(x) ((x) == AP_MI2S16 ? 512 : (x) == AP_MI2S17 ? 512 : 1024)

enum i2s_wlen_type {
	BIT12_WLEN = 1,
	BIT16_WLEN = 2,
	BIT20_WLEN = 3,
	BIT24_WLEN = 4,
	BIT32_WLEN = 5,
};

enum i2s_ms_mode_type {
	I2S_SLAVE_MODE = 0,
	I2S_MASTER_MODE,
};

enum i2s_mode_type {
	I2S_MODE = 0,
	TDM_MODE,
};

enum i2s_channel_num_type {
	I2S_CHN_NUM_RESERVED = 0,
	I2S_CHN_NUM_1,
	I2S_CHN_NUM_2,
	I2S_CHN_NUM_3,
	I2S_CHN_NUM_4,
	I2S_CHN_NUM_5,
	I2S_CHN_NUM_6,
	I2S_CHN_NUM_7,
	I2S_CHN_NUM_8,
	I2S_CHN_NUM_9,
	I2S_CHN_NUM_10,
	I2S_CHN_NUM_11,
	I2S_CHN_NUM_12,
	I2S_CHN_NUM_13,
	I2S_CHN_NUM_14,
	I2S_CHN_NUM_15,
	I2S_CHN_NUM_16,
};

enum B_WIDTH {
	B_WIDTH_1 = 1,
	B_WIDTH_2,
	B_WIDTH_3,
	B_WIDTH_4,
	B_WIDTH_5,
	B_WIDTH_6,
	B_WIDTH_7,
	B_WIDTH_8,
	B_WIDTH_9,
	B_WIDTH_10,
	B_WIDTH_11,
	B_WIDTH_12,
	B_WIDTH_13,
	B_WIDTH_14,
	B_WIDTH_15,
	B_WIDTH_16,
	B_WIDTH_17,
	B_WIDTH_18,
	B_WIDTH_24 = 24,
	B_WIDTH_25,
	B_WIDTH_26,
	B_WIDTH_27,
	B_WIDTH_28,
	B_WIDTH_29,
	B_WIDTH_30,
	B_WIDTH_31,
	B_WIDTH_32 = 32,
};

enum i2s_intr_type {
	INTR_UNMASK = 0,
	INTR_MASK,
};

struct param_type {
	uint32_t sample_rate;
	uint16_t bit_width;
	uint16_t channel_num;
};

struct i2s_sts_type {
	enum i2s_channel_num_type chan_num;
	uint32_t sample_rate;
	uint16_t bit_width;
	uint16_t enable;
};

struct i2s_interface_priv {
	void __iomem *crg_regmap;
	void __iomem *regmap;
	uint16_t task_period;
	uint16_t sample_nums;

	enum i2s_ms_mode_type ms_mode;
	enum i2s_mode_type i2s_mode;
	struct i2s_sts_type i2s_sts;
	uint16_t iis_slots;
	uint16_t ae_watermark;
	uint16_t af_watermark;
	struct param_type *data_type;
	struct param_type *interface_type;

	unsigned int use_dma;

	uint16_t rx_mask;
	uint16_t tx_mask;

	void *read_vaddr;
	uint16_t read_size;
};

int i2s_startup(struct i2s_interface_priv *i2s_p);
int i2s_shutdown(struct i2s_interface_priv *i2s_p);
int i2s_trigger_start(struct i2s_interface_priv *i2s_p);
int i2s_trigger_stop(struct i2s_interface_priv *i2s_p);
int i2s_write(struct i2s_interface_priv *i2s_p);
int i2s_read(struct i2s_interface_priv *i2s_p);

#endif

