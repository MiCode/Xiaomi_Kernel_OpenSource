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

#ifndef XR_AUDIF_REG_H_
#define XR_AUDIF_REG_H_

#define audif_ap_irq  (86)
#define audif_ar_irq  (87)

#define AUD_IF_BASE_ADDR                  (xr_audif_reg_get())
/* register list*/
#define AUDIO_CRG_BASE                    (0xCE800000)

#define AUD_IF_CFG_ADDR                   (AUD_IF_BASE_ADDR + 0x0)
#define AUD_IF_AFIFO_ADDR                 (AUD_IF_BASE_ADDR + 0x800)
/* register list tag0630*/
#define AP_FIFO_L                         (AUD_IF_AFIFO_ADDR + 0x0000)
#define AP_FIFO_R                         (AUD_IF_AFIFO_ADDR + 0x0004)
#define DA0_FIFO_L                        (AUD_IF_AFIFO_ADDR + 0x0008)
#define DA0_FIFO_R                        (AUD_IF_AFIFO_ADDR + 0x000C)
#define DA1_FIFO_L                        (AUD_IF_AFIFO_ADDR + 0x0010)
#define DA1_FIFO_R                        (AUD_IF_AFIFO_ADDR + 0x0014)
#define DA2_FIFO                          (AUD_IF_AFIFO_ADDR + 0x0018)
#define DA3_FIFO                          (AUD_IF_AFIFO_ADDR + 0x001C)
#define AR_FIFO_L                         (AUD_IF_AFIFO_ADDR + 0x0020)
#define AR_FIFO_R                         (AUD_IF_AFIFO_ADDR + 0x0024)
#define AD0_FIFO_L                        (AUD_IF_AFIFO_ADDR + 0x0028)
#define AD0_FIFO_R                        (AUD_IF_AFIFO_ADDR + 0x002C)
#define AD1_FIFO_L                        (AUD_IF_AFIFO_ADDR + 0x0030)
#define AD1_FIFO_R                        (AUD_IF_AFIFO_ADDR + 0x0034)
#define AD2_FIFO_L                        (AUD_IF_AFIFO_ADDR + 0x0038)
#define AD2_FIFO_R                        (AUD_IF_AFIFO_ADDR + 0x003C)
#define AD3_FIFO_L                        (AUD_IF_AFIFO_ADDR + 0x0040)
#define AD3_FIFO_R                        (AUD_IF_AFIFO_ADDR + 0x0044)
#define AD4_FIFO                          (AUD_IF_AFIFO_ADDR + 0x0048)

#define AUDIF_DAC_FORMAT_CFG              (AUD_IF_CFG_ADDR + 0x0000)
#define AUDIF_FS_MODE_CFG                 (AUD_IF_CFG_ADDR + 0x0004)
#define AUDIF_DAC_SRC_CFG                 (AUD_IF_CFG_ADDR + 0x0008)
#define AUDIF_DAC0_DG0_CFG                (AUD_IF_CFG_ADDR + 0x000C)
#define AUDIF_DAC1_DG0_CFG                (AUD_IF_CFG_ADDR + 0x0010)
#define AUDIF_DAC_DG0_STP                 (AUD_IF_CFG_ADDR + 0x0014)
#define AUDIF_AP_DG_CFG                   (AUD_IF_CFG_ADDR + 0x0018)
#define AUDIF_AP_DG_STP                   (AUD_IF_CFG_ADDR + 0x001C)
#define AUDIF_DAC_MIX0_CFG                (AUD_IF_CFG_ADDR + 0x0020)
#define AUDIF_DAC_MIX2_CFG                (AUD_IF_CFG_ADDR + 0x0024)
#define AUDIF_DAC_MIX1_CFG                (AUD_IF_CFG_ADDR + 0x0028)
#define AUDIF_DAC0_MIX1_DG_CFG0           (AUD_IF_CFG_ADDR + 0x002C)
#define AUDIF_DAC0_MIX1_DG_CFG1           (AUD_IF_CFG_ADDR + 0x0030)
#define AUDIF_DAC1_MIX1_DG_CFG0           (AUD_IF_CFG_ADDR + 0x0034)
#define AUDIF_DAC1_MIX1_DG_CFG1           (AUD_IF_CFG_ADDR + 0x0038)
#define AUDIF_DAC_MODULE_SWITCH           (AUD_IF_CFG_ADDR + 0x003C)
#define AUDIF_DAC_EQ_DG_STP               (AUD_IF_CFG_ADDR + 0x0040)
#define AUDIF_DAC0_EQ6_COEF0              (AUD_IF_CFG_ADDR + 0x0044)
#define AUDIF_DAC0_EQ6_COEF1              (AUD_IF_CFG_ADDR + 0x0048)
#define AUDIF_DAC0_EQ6_COEF2              (AUD_IF_CFG_ADDR + 0x004C)
#define AUDIF_DAC0_EQ6_COEF3              (AUD_IF_CFG_ADDR + 0x0050)
#define AUDIF_DAC0_EQ6_COEF4              (AUD_IF_CFG_ADDR + 0x0054)
#define AUDIF_DAC0_EQ6_COEF5              (AUD_IF_CFG_ADDR + 0x0058)
#define AUDIF_DAC0_EQ6_COEF6              (AUD_IF_CFG_ADDR + 0x005C)
#define AUDIF_DAC0_EQ6_COEF7              (AUD_IF_CFG_ADDR + 0x0060)
#define AUDIF_DAC0_EQ6_COEF8              (AUD_IF_CFG_ADDR + 0x0064)
#define AUDIF_DAC0_EQ6_COEF9              (AUD_IF_CFG_ADDR + 0x0068)
#define AUDIF_DAC0_EQ6_COEF10             (AUD_IF_CFG_ADDR + 0x006C)
#define AUDIF_DAC0_EQ6_COEF11             (AUD_IF_CFG_ADDR + 0x0070)
#define AUDIF_DAC0_EQ6_COEF12             (AUD_IF_CFG_ADDR + 0x0074)
#define AUDIF_DAC0_EQ6_COEF13             (AUD_IF_CFG_ADDR + 0x0078)
#define AUDIF_DAC0_EQ6_COEF14             (AUD_IF_CFG_ADDR + 0x007C)
#define AUDIF_DAC0_EQ6_COEF15             (AUD_IF_CFG_ADDR + 0x0080)
#define AUDIF_DAC0_EQ6_COEF16             (AUD_IF_CFG_ADDR + 0x0084)
#define AUDIF_DAC0_EQ6_COEF17             (AUD_IF_CFG_ADDR + 0x0088)
#define AUDIF_DAC0_EQ6_COEF18             (AUD_IF_CFG_ADDR + 0x008C)
#define AUDIF_DAC0_EQ6_COEF19             (AUD_IF_CFG_ADDR + 0x0090)
#define AUDIF_DAC0_EQ6_COEF20             (AUD_IF_CFG_ADDR + 0x0094)
#define AUDIF_DAC0_EQ6_COEF21             (AUD_IF_CFG_ADDR + 0x0098)
#define AUDIF_DAC0_EQ6_COEF22             (AUD_IF_CFG_ADDR + 0x009C)
#define AUDIF_DAC0_EQ6_COEF23             (AUD_IF_CFG_ADDR + 0x00A0)
#define AUDIF_DAC0_EQ6_COEF24             (AUD_IF_CFG_ADDR + 0x00A4)
#define AUDIF_DAC1_EQ6_COEF0              (AUD_IF_CFG_ADDR + 0x00A8)
#define AUDIF_DAC1_EQ6_COEF1              (AUD_IF_CFG_ADDR + 0x00AC)
#define AUDIF_DAC1_EQ6_COEF2              (AUD_IF_CFG_ADDR + 0x00B0)
#define AUDIF_DAC1_EQ6_COEF3              (AUD_IF_CFG_ADDR + 0x00B4)
#define AUDIF_DAC1_EQ6_COEF4              (AUD_IF_CFG_ADDR + 0x00B8)
#define AUDIF_DAC1_EQ6_COEF5              (AUD_IF_CFG_ADDR + 0x00BC)
#define AUDIF_DAC1_EQ6_COEF6              (AUD_IF_CFG_ADDR + 0x00C0)
#define AUDIF_DAC1_EQ6_COEF7              (AUD_IF_CFG_ADDR + 0x00C4)
#define AUDIF_DAC1_EQ6_COEF8              (AUD_IF_CFG_ADDR + 0x00C8)
#define AUDIF_DAC1_EQ6_COEF9              (AUD_IF_CFG_ADDR + 0x00CC)
#define AUDIF_DAC1_EQ6_COEF10             (AUD_IF_CFG_ADDR + 0x00D0)
#define AUDIF_DAC1_EQ6_COEF11             (AUD_IF_CFG_ADDR + 0x00D4)
#define AUDIF_DAC1_EQ6_COEF12             (AUD_IF_CFG_ADDR + 0x00D8)
#define AUDIF_DAC1_EQ6_COEF13             (AUD_IF_CFG_ADDR + 0x00DC)
#define AUDIF_DAC1_EQ6_COEF14             (AUD_IF_CFG_ADDR + 0x00E0)
#define AUDIF_DAC1_EQ6_COEF15             (AUD_IF_CFG_ADDR + 0x00E4)
#define AUDIF_DAC1_EQ6_COEF16             (AUD_IF_CFG_ADDR + 0x00E8)
#define AUDIF_DAC1_EQ6_COEF17             (AUD_IF_CFG_ADDR + 0x00EC)
#define AUDIF_DAC1_EQ6_COEF18             (AUD_IF_CFG_ADDR + 0x00F0)
#define AUDIF_DAC1_EQ6_COEF19             (AUD_IF_CFG_ADDR + 0x00F4)
#define AUDIF_DAC1_EQ6_COEF20             (AUD_IF_CFG_ADDR + 0x00F8)
#define AUDIF_DAC1_EQ6_COEF21             (AUD_IF_CFG_ADDR + 0x00FC)
#define AUDIF_DAC1_EQ6_COEF22             (AUD_IF_CFG_ADDR + 0x0100)
#define AUDIF_DAC1_EQ6_COEF23             (AUD_IF_CFG_ADDR + 0x0104)
#define AUDIF_DAC1_EQ6_COEF24             (AUD_IF_CFG_ADDR + 0x0108)
#define AUDIF_DAC0_EQ4_COEF0              (AUD_IF_CFG_ADDR + 0x010C)
#define AUDIF_DAC0_EQ4_COEF1              (AUD_IF_CFG_ADDR + 0x0110)
#define AUDIF_DAC0_EQ4_COEF2              (AUD_IF_CFG_ADDR + 0x0114)
#define AUDIF_DAC0_EQ4_COEF3              (AUD_IF_CFG_ADDR + 0x0118)
#define AUDIF_DAC0_EQ4_COEF4              (AUD_IF_CFG_ADDR + 0x011C)
#define AUDIF_DAC0_EQ4_COEF5              (AUD_IF_CFG_ADDR + 0x0120)
#define AUDIF_DAC0_EQ4_COEF6              (AUD_IF_CFG_ADDR + 0x0124)
#define AUDIF_DAC0_EQ4_COEF7              (AUD_IF_CFG_ADDR + 0x0128)
#define AUDIF_DAC0_EQ4_COEF8              (AUD_IF_CFG_ADDR + 0x012C)
#define AUDIF_DAC0_EQ4_COEF9              (AUD_IF_CFG_ADDR + 0x0130)
#define AUDIF_DAC0_EQ4_COEF10             (AUD_IF_CFG_ADDR + 0x0134)
#define AUDIF_DAC0_EQ4_COEF11             (AUD_IF_CFG_ADDR + 0x0138)
#define AUDIF_DAC0_EQ4_COEF12             (AUD_IF_CFG_ADDR + 0x013C)
#define AUDIF_DAC0_EQ4_COEF13             (AUD_IF_CFG_ADDR + 0x0140)
#define AUDIF_DAC0_EQ4_COEF14             (AUD_IF_CFG_ADDR + 0x0144)
#define AUDIF_DAC0_EQ4_COEF15             (AUD_IF_CFG_ADDR + 0x0148)
#define AUDIF_DAC0_EQ2_COEF0              (AUD_IF_CFG_ADDR + 0x014C)
#define AUDIF_DAC0_EQ2_COEF1              (AUD_IF_CFG_ADDR + 0x0150)
#define AUDIF_DAC0_EQ2_COEF2              (AUD_IF_CFG_ADDR + 0x0154)
#define AUDIF_DAC0_EQ2_COEF3              (AUD_IF_CFG_ADDR + 0x0158)
#define AUDIF_DAC0_EQ2_COEF4              (AUD_IF_CFG_ADDR + 0x015C)
#define AUDIF_DAC0_EQ2_COEF5              (AUD_IF_CFG_ADDR + 0x0160)
#define AUDIF_DAC0_EQ2_COEF6              (AUD_IF_CFG_ADDR + 0x0164)
#define AUDIF_DAC0_EQ2_COEF7              (AUD_IF_CFG_ADDR + 0x0168)
#define AUDIF_DAC0_DG1_DG2_L_COEF         (AUD_IF_CFG_ADDR + 0x016C)
#define AUDIF_DAC0_DG1_DG2_R_COEF         (AUD_IF_CFG_ADDR + 0x0170)
#define AUDIF_DAC1_EQ4_COEF0              (AUD_IF_CFG_ADDR + 0x0174)
#define AUDIF_DAC1_EQ4_COEF1              (AUD_IF_CFG_ADDR + 0x0178)
#define AUDIF_DAC1_EQ4_COEF2              (AUD_IF_CFG_ADDR + 0x017C)
#define AUDIF_DAC1_EQ4_COEF3              (AUD_IF_CFG_ADDR + 0x0180)
#define AUDIF_DAC1_EQ4_COEF4              (AUD_IF_CFG_ADDR + 0x0184)
#define AUDIF_DAC1_EQ4_COEF5              (AUD_IF_CFG_ADDR + 0x0188)
#define AUDIF_DAC1_EQ4_COEF6              (AUD_IF_CFG_ADDR + 0x018C)
#define AUDIF_DAC1_EQ4_COEF7              (AUD_IF_CFG_ADDR + 0x0190)
#define AUDIF_DAC1_EQ4_COEF8              (AUD_IF_CFG_ADDR + 0x0194)
#define AUDIF_DAC1_EQ4_COEF9              (AUD_IF_CFG_ADDR + 0x0198)
#define AUDIF_DAC1_EQ4_COEF10             (AUD_IF_CFG_ADDR + 0x019C)
#define AUDIF_DAC1_EQ4_COEF11             (AUD_IF_CFG_ADDR + 0x01A0)
#define AUDIF_DAC1_EQ4_COEF12             (AUD_IF_CFG_ADDR + 0x01A4)
#define AUDIF_DAC1_EQ4_COEF13             (AUD_IF_CFG_ADDR + 0x01A8)
#define AUDIF_DAC1_EQ4_COEF14             (AUD_IF_CFG_ADDR + 0x01AC)
#define AUDIF_DAC1_EQ4_COEF15             (AUD_IF_CFG_ADDR + 0x01B0)
#define AUDIF_DAC1_EQ2_COEF0              (AUD_IF_CFG_ADDR + 0x01B4)
#define AUDIF_DAC1_EQ2_COEF1              (AUD_IF_CFG_ADDR + 0x01B8)
#define AUDIF_DAC1_EQ2_COEF2              (AUD_IF_CFG_ADDR + 0x01BC)
#define AUDIF_DAC1_EQ2_COEF3              (AUD_IF_CFG_ADDR + 0x01C0)
#define AUDIF_DAC1_EQ2_COEF4              (AUD_IF_CFG_ADDR + 0x01C4)
#define AUDIF_DAC1_EQ2_COEF5              (AUD_IF_CFG_ADDR + 0x01C8)
#define AUDIF_DAC1_EQ2_COEF6              (AUD_IF_CFG_ADDR + 0x01CC)
#define AUDIF_DAC1_EQ2_COEF7              (AUD_IF_CFG_ADDR + 0x01D0)
#define AUDIF_DAC1_DG1_DG2_L_COEF         (AUD_IF_CFG_ADDR + 0x01D4)
#define AUDIF_DAC1_DG1_DG2_R_COEF         (AUD_IF_CFG_ADDR + 0x01D8)
#define AUDIF_DAC0_MBDRC_CFG0             (AUD_IF_CFG_ADDR + 0x01DC)
#define AUDIF_DAC0_MBDRC_CFG1             (AUD_IF_CFG_ADDR + 0x01E0)
#define AUDIF_DAC0_MBDRC_LOW_LP_COEF0     (AUD_IF_CFG_ADDR + 0x01E4)
#define AUDIF_DAC0_MBDRC_LOW_LP_COEF1     (AUD_IF_CFG_ADDR + 0x01E8)
#define AUDIF_DAC0_MBDRC_LOW_LP_COEF2     (AUD_IF_CFG_ADDR + 0x01EC)
#define AUDIF_DAC0_MBDRC_LOW_LP_COEF3     (AUD_IF_CFG_ADDR + 0x01F0)
#define AUDIF_DAC0_MBDRC_LOW_LP_COEF4     (AUD_IF_CFG_ADDR + 0x01F4)
#define AUDIF_DAC0_MBDRC_LOW_HP_COEF0     (AUD_IF_CFG_ADDR + 0x01F8)
#define AUDIF_DAC0_MBDRC_LOW_HP_COEF1     (AUD_IF_CFG_ADDR + 0x01FC)
#define AUDIF_DAC0_MBDRC_LOW_HP_COEF2     (AUD_IF_CFG_ADDR + 0x0200)
#define AUDIF_DAC0_MBDRC_LOW_HP_COEF3     (AUD_IF_CFG_ADDR + 0x0204)
#define AUDIF_DAC0_MBDRC_LOW_HP_COEF4     (AUD_IF_CFG_ADDR + 0x0208)
#define AUDIF_DAC0_MBDRC_MID_LP_COEF0     (AUD_IF_CFG_ADDR + 0x020C)
#define AUDIF_DAC0_MBDRC_MID_LP_COEF1     (AUD_IF_CFG_ADDR + 0x0210)
#define AUDIF_DAC0_MBDRC_MID_LP_COEF2     (AUD_IF_CFG_ADDR + 0x0214)
#define AUDIF_DAC0_MBDRC_MID_LP_COEF3     (AUD_IF_CFG_ADDR + 0x0218)
#define AUDIF_DAC0_MBDRC_MID_LP_COEF4     (AUD_IF_CFG_ADDR + 0x021C)
#define AUDIF_DAC0_MBDRC_MID_HP_COEF0     (AUD_IF_CFG_ADDR + 0x0220)
#define AUDIF_DAC0_MBDRC_MID_HP_COEF1     (AUD_IF_CFG_ADDR + 0x0224)
#define AUDIF_DAC0_MBDRC_MID_HP_COEF2     (AUD_IF_CFG_ADDR + 0x0228)
#define AUDIF_DAC0_MBDRC_MID_HP_COEF3     (AUD_IF_CFG_ADDR + 0x022C)
#define AUDIF_DAC0_MBDRC_MID_HP_COEF4     (AUD_IF_CFG_ADDR + 0x0230)
#define AUDIF_DAC0_MBDRC_LOWDRC_COEF0     (AUD_IF_CFG_ADDR + 0x0234)
#define AUDIF_DAC0_MBDRC_LOWDRC_COEF1     (AUD_IF_CFG_ADDR + 0x0238)
#define AUDIF_DAC0_MBDRC_LOWDRC_COEF2     (AUD_IF_CFG_ADDR + 0x023C)
#define AUDIF_DAC0_MBDRC_LOWDRC_COEF3     (AUD_IF_CFG_ADDR + 0x0240)
#define AUDIF_DAC0_MBDRC_LOWDRC_COEF4     (AUD_IF_CFG_ADDR + 0x0244)
#define AUDIF_DAC0_MBDRC_LOWDRC_COEF5     (AUD_IF_CFG_ADDR + 0x0248)
#define AUDIF_DAC0_MBDRC_LOWDRC_COEF6     (AUD_IF_CFG_ADDR + 0x024C)
#define AUDIF_DAC0_MBDRC_LOWDRC_COEF7     (AUD_IF_CFG_ADDR + 0x0250)
#define AUDIF_DAC0_MBDRC_LOWDRC_COEF8     (AUD_IF_CFG_ADDR + 0x0254)
#define AUDIF_DAC0_MBDRC_MIDDRC_COEF0     (AUD_IF_CFG_ADDR + 0x0258)
#define AUDIF_DAC0_MBDRC_MIDDRC_COEF1     (AUD_IF_CFG_ADDR + 0x025C)
#define AUDIF_DAC0_MBDRC_MIDDRC_COEF2     (AUD_IF_CFG_ADDR + 0x0260)
#define AUDIF_DAC0_MBDRC_MIDDRC_COEF3     (AUD_IF_CFG_ADDR + 0x0264)
#define AUDIF_DAC0_MBDRC_MIDDRC_COEF4     (AUD_IF_CFG_ADDR + 0x0268)
#define AUDIF_DAC0_MBDRC_MIDDRC_COEF5     (AUD_IF_CFG_ADDR + 0x026C)
#define AUDIF_DAC0_MBDRC_MIDDRC_COEF6     (AUD_IF_CFG_ADDR + 0x0270)
#define AUDIF_DAC0_MBDRC_MIDDRC_COEF7     (AUD_IF_CFG_ADDR + 0x0274)
#define AUDIF_DAC0_MBDRC_MIDDRC_COEF8     (AUD_IF_CFG_ADDR + 0x0278)
#define AUDIF_DAC0_MBDRC_HIGHDRC_COEF0    (AUD_IF_CFG_ADDR + 0x027C)
#define AUDIF_DAC0_MBDRC_HIGHDRC_COEF1    (AUD_IF_CFG_ADDR + 0x0280)
#define AUDIF_DAC0_MBDRC_HIGHDRC_COEF2    (AUD_IF_CFG_ADDR + 0x0284)
#define AUDIF_DAC0_MBDRC_HIGHDRC_COEF3    (AUD_IF_CFG_ADDR + 0x0288)
#define AUDIF_DAC0_MBDRC_HIGHDRC_COEF4    (AUD_IF_CFG_ADDR + 0x028C)
#define AUDIF_DAC0_MBDRC_HIGHDRC_COEF5    (AUD_IF_CFG_ADDR + 0x0290)
#define AUDIF_DAC0_MBDRC_HIGHDRC_COEF6    (AUD_IF_CFG_ADDR + 0x0294)
#define AUDIF_DAC0_MBDRC_HIGHDRC_COEF7    (AUD_IF_CFG_ADDR + 0x0298)
#define AUDIF_DAC0_MBDRC_HIGHDRC_COEF8    (AUD_IF_CFG_ADDR + 0x029C)
#define AUDIF_DAC0_MBDRC_POSTDRC_COEF0    (AUD_IF_CFG_ADDR + 0x02A0)
#define AUDIF_DAC0_MBDRC_POSTDRC_COEF1    (AUD_IF_CFG_ADDR + 0x02A4)
#define AUDIF_DAC0_MBDRC_POSTDRC_COEF2    (AUD_IF_CFG_ADDR + 0x02A8)
#define AUDIF_DAC0_MBDRC_POSTDRC_COEF3    (AUD_IF_CFG_ADDR + 0x02AC)
#define AUDIF_DAC0_MBDRC_POSTDRC_COEF4    (AUD_IF_CFG_ADDR + 0x02B0)
#define AUDIF_DAC0_MBDRC_POSTDRC_COEF5    (AUD_IF_CFG_ADDR + 0x02B4)
#define AUDIF_DAC0_MBDRC_POSTDRC_COEF6    (AUD_IF_CFG_ADDR + 0x02B8)
#define AUDIF_DAC0_MBDRC_POSTDRC_COEF7    (AUD_IF_CFG_ADDR + 0x02BC)
#define AUDIF_DAC0_MBDRC_POSTDRC_COEF8    (AUD_IF_CFG_ADDR + 0x02C0)
#define AUDIF_DAC1_MBDRC_CFG0             (AUD_IF_CFG_ADDR + 0x02C4)
#define AUDIF_DAC1_MBDRC_CFG1             (AUD_IF_CFG_ADDR + 0x02C8)
#define AUDIF_DAC1_MBDRC_LOW_LP_COEF0     (AUD_IF_CFG_ADDR + 0x02CC)
#define AUDIF_DAC1_MBDRC_LOW_LP_COEF1     (AUD_IF_CFG_ADDR + 0x02D0)
#define AUDIF_DAC1_MBDRC_LOW_LP_COEF2     (AUD_IF_CFG_ADDR + 0x02D4)
#define AUDIF_DAC1_MBDRC_LOW_LP_COEF3     (AUD_IF_CFG_ADDR + 0x02D8)
#define AUDIF_DAC1_MBDRC_LOW_LP_COEF4     (AUD_IF_CFG_ADDR + 0x02DC)
#define AUDIF_DAC1_MBDRC_LOW_HP_COEF0     (AUD_IF_CFG_ADDR + 0x02E0)
#define AUDIF_DAC1_MBDRC_LOW_HP_COEF1     (AUD_IF_CFG_ADDR + 0x02E4)
#define AUDIF_DAC1_MBDRC_LOW_HP_COEF2     (AUD_IF_CFG_ADDR + 0x02E8)
#define AUDIF_DAC1_MBDRC_LOW_HP_COEF3     (AUD_IF_CFG_ADDR + 0x02EC)
#define AUDIF_DAC1_MBDRC_LOW_HP_COEF4     (AUD_IF_CFG_ADDR + 0x02F0)
#define AUDIF_DAC1_MBDRC_MID_LP_COEF0     (AUD_IF_CFG_ADDR + 0x02F4)
#define AUDIF_DAC1_MBDRC_MID_LP_COEF1     (AUD_IF_CFG_ADDR + 0x02F8)
#define AUDIF_DAC1_MBDRC_MID_LP_COEF2     (AUD_IF_CFG_ADDR + 0x02FC)
#define AUDIF_DAC1_MBDRC_MID_LP_COEF3     (AUD_IF_CFG_ADDR + 0x0300)
#define AUDIF_DAC1_MBDRC_MID_LP_COEF4     (AUD_IF_CFG_ADDR + 0x0304)
#define AUDIF_DAC1_MBDRC_MID_HP_COEF0     (AUD_IF_CFG_ADDR + 0x0308)
#define AUDIF_DAC1_MBDRC_MID_HP_COEF1     (AUD_IF_CFG_ADDR + 0x030C)
#define AUDIF_DAC1_MBDRC_MID_HP_COEF2     (AUD_IF_CFG_ADDR + 0x0310)
#define AUDIF_DAC1_MBDRC_MID_HP_COEF3     (AUD_IF_CFG_ADDR + 0x0314)
#define AUDIF_DAC1_MBDRC_MID_HP_COEF4     (AUD_IF_CFG_ADDR + 0x0318)
#define AUDIF_DAC1_MBDRC_LOWDRC_COEF0     (AUD_IF_CFG_ADDR + 0x031C)
#define AUDIF_DAC1_MBDRC_LOWDRC_COEF1     (AUD_IF_CFG_ADDR + 0x0320)
#define AUDIF_DAC1_MBDRC_LOWDRC_COEF2     (AUD_IF_CFG_ADDR + 0x0324)
#define AUDIF_DAC1_MBDRC_LOWDRC_COEF3     (AUD_IF_CFG_ADDR + 0x0328)
#define AUDIF_DAC1_MBDRC_LOWDRC_COEF4     (AUD_IF_CFG_ADDR + 0x032C)
#define AUDIF_DAC1_MBDRC_LOWDRC_COEF5     (AUD_IF_CFG_ADDR + 0x0330)
#define AUDIF_DAC1_MBDRC_LOWDRC_COEF6     (AUD_IF_CFG_ADDR + 0x0334)
#define AUDIF_DAC1_MBDRC_LOWDRC_COEF7     (AUD_IF_CFG_ADDR + 0x0338)
#define AUDIF_DAC1_MBDRC_LOWDRC_COEF8     (AUD_IF_CFG_ADDR + 0x033C)
#define AUDIF_DAC1_MBDRC_MIDDRC_COEF0     (AUD_IF_CFG_ADDR + 0x0340)
#define AUDIF_DAC1_MBDRC_MIDDRC_COEF1     (AUD_IF_CFG_ADDR + 0x0344)
#define AUDIF_DAC1_MBDRC_MIDDRC_COEF2     (AUD_IF_CFG_ADDR + 0x0348)
#define AUDIF_DAC1_MBDRC_MIDDRC_COEF3     (AUD_IF_CFG_ADDR + 0x034C)
#define AUDIF_DAC1_MBDRC_MIDDRC_COEF4     (AUD_IF_CFG_ADDR + 0x0350)
#define AUDIF_DAC1_MBDRC_MIDDRC_COEF5     (AUD_IF_CFG_ADDR + 0x0354)
#define AUDIF_DAC1_MBDRC_MIDDRC_COEF6     (AUD_IF_CFG_ADDR + 0x0358)
#define AUDIF_DAC1_MBDRC_MIDDRC_COEF7     (AUD_IF_CFG_ADDR + 0x035C)
#define AUDIF_DAC1_MBDRC_MIDDRC_COEF8     (AUD_IF_CFG_ADDR + 0x0360)
#define AUDIF_DAC1_MBDRC_HIGHDRC_COEF0    (AUD_IF_CFG_ADDR + 0x0364)
#define AUDIF_DAC1_MBDRC_HIGHDRC_COEF1    (AUD_IF_CFG_ADDR + 0x0368)
#define AUDIF_DAC1_MBDRC_HIGHDRC_COEF2    (AUD_IF_CFG_ADDR + 0x036C)
#define AUDIF_DAC1_MBDRC_HIGHDRC_COEF3    (AUD_IF_CFG_ADDR + 0x0370)
#define AUDIF_DAC1_MBDRC_HIGHDRC_COEF4    (AUD_IF_CFG_ADDR + 0x0374)
#define AUDIF_DAC1_MBDRC_HIGHDRC_COEF5    (AUD_IF_CFG_ADDR + 0x0378)
#define AUDIF_DAC1_MBDRC_HIGHDRC_COEF6    (AUD_IF_CFG_ADDR + 0x037C)
#define AUDIF_DAC1_MBDRC_HIGHDRC_COEF7    (AUD_IF_CFG_ADDR + 0x0380)
#define AUDIF_DAC1_MBDRC_HIGHDRC_COEF8    (AUD_IF_CFG_ADDR + 0x0384)
#define AUDIF_DAC1_MBDRC_POSTDRC_COEF0    (AUD_IF_CFG_ADDR + 0x0388)
#define AUDIF_DAC1_MBDRC_POSTDRC_COEF1    (AUD_IF_CFG_ADDR + 0x038C)
#define AUDIF_DAC1_MBDRC_POSTDRC_COEF2    (AUD_IF_CFG_ADDR + 0x0390)
#define AUDIF_DAC1_MBDRC_POSTDRC_COEF3    (AUD_IF_CFG_ADDR + 0x0394)
#define AUDIF_DAC1_MBDRC_POSTDRC_COEF4    (AUD_IF_CFG_ADDR + 0x0398)
#define AUDIF_DAC1_MBDRC_POSTDRC_COEF5    (AUD_IF_CFG_ADDR + 0x039C)
#define AUDIF_DAC1_MBDRC_POSTDRC_COEF6    (AUD_IF_CFG_ADDR + 0x03A0)
#define AUDIF_DAC1_MBDRC_POSTDRC_COEF7    (AUD_IF_CFG_ADDR + 0x03A4)
#define AUDIF_DAC1_MBDRC_POSTDRC_COEF8    (AUD_IF_CFG_ADDR + 0x03A8)
#define AUDIF_DAC_LIMITER_THD             (AUD_IF_CFG_ADDR + 0x03AC)
#define AUDIF_DAC_OUTPUT_CFG              (AUD_IF_CFG_ADDR + 0x03B0)
#define AUDIF_IIS_TX_CFG0                 (AUD_IF_CFG_ADDR + 0x03B4)
#define AUDIF_IIS_TX_CFG1                 (AUD_IF_CFG_ADDR + 0x03B8)
#define AUDIF_IIS_SLOT_EN0                (AUD_IF_CFG_ADDR + 0x03BC)
#define AUDIF_IIS_SLOT_EN1                (AUD_IF_CFG_ADDR + 0x03C0)
#define AUDIF_IIS_FORMAT_CFG              (AUD_IF_CFG_ADDR + 0x03C4)
#define AUDIF_ADC_IIS_CFG0                (AUD_IF_CFG_ADDR + 0x03C8)
#define AUDIF_ADC_IIS_CFG1                (AUD_IF_CFG_ADDR + 0x03CC)
#define AUDIF_ADC_IIS_CFG2                (AUD_IF_CFG_ADDR + 0x03D0)
#define AUDIF_ADC_MUX_CFG                 (AUD_IF_CFG_ADDR + 0x03D4)
#define AUDIF_ST0_CFG0                    (AUD_IF_CFG_ADDR + 0x03D8)
#define AUDIF_ST0_CFG1                    (AUD_IF_CFG_ADDR + 0x03DC)
#define AUDIF_ST0_CFG2                    (AUD_IF_CFG_ADDR + 0x03E0)
#define AUDIF_ST0_CFG3                    (AUD_IF_CFG_ADDR + 0x03E4)
#define AUDIF_ST1_CFG0                    (AUD_IF_CFG_ADDR + 0x03E8)
#define AUDIF_ST1_CFG1                    (AUD_IF_CFG_ADDR + 0x03EC)
#define AUDIF_ST1_CFG2                    (AUD_IF_CFG_ADDR + 0x03F0)
#define AUDIF_ST1_CFG3                    (AUD_IF_CFG_ADDR + 0x03F4)
#define AUDIF_ST_DG_STP                   (AUD_IF_CFG_ADDR + 0x03F8)
#define AUDIF_ADC_SRC_CFG0                (AUD_IF_CFG_ADDR + 0x03FC)
#define AUDIF_ADC_SRC_CFG1                (AUD_IF_CFG_ADDR + 0x0400)
#define AUDIF_ADC_DG_STP                  (AUD_IF_CFG_ADDR + 0x0404)
#define AUDIF_ADC0_HPF_CFG                (AUD_IF_CFG_ADDR + 0x0408)
#define AUDIF_ADC0_DG_CFG                 (AUD_IF_CFG_ADDR + 0x040C)
#define AUDIF_ADC1_HPF_CFG                (AUD_IF_CFG_ADDR + 0x0410)
#define AUDIF_ADC1_DG_CFG                 (AUD_IF_CFG_ADDR + 0x0414)
#define AUDIF_ADC2_HPF_CFG                (AUD_IF_CFG_ADDR + 0x0418)
#define AUDIF_ADC2_DG_CFG                 (AUD_IF_CFG_ADDR + 0x041C)
#define AUDIF_ADC3_HPF_CFG                (AUD_IF_CFG_ADDR + 0x0420)
#define AUDIF_ADC3_DG_CFG                 (AUD_IF_CFG_ADDR + 0x0424)
#define AUDIF_AR_CFG                      (AUD_IF_CFG_ADDR + 0x0428)
#define FULL_EMPTY_INTR_MASK              (AUD_IF_CFG_ADDR + 0x042C)
#define AFULL_AEMPTY_INTR_MASK            (AUD_IF_CFG_ADDR + 0x0430)
#define AD_FIFO_ENABLE                    (AUD_IF_CFG_ADDR + 0x0434)
#define AF_AE_LEVEL_AFIFO_WRAP_AP         (AUD_IF_CFG_ADDR + 0x0438)
#define AF_AE_LEVEL_AFIFO_WRAP_DA0        (AUD_IF_CFG_ADDR + 0x043C)
#define AF_AE_LEVEL_AFIFO_WRAP_DA1        (AUD_IF_CFG_ADDR + 0x0440)
#define AF_AE_LEVEL_AFIFO_WRAP_DA2        (AUD_IF_CFG_ADDR + 0x0444)
#define AF_AE_LEVEL_AFIFO_WRAP_DA3        (AUD_IF_CFG_ADDR + 0x0448)
#define AF_AE_LEVEL_AFIFO_WRAP_AR         (AUD_IF_CFG_ADDR + 0x044C)
#define AF_AE_LEVEL_AFIFO_WRAP_AD0        (AUD_IF_CFG_ADDR + 0x0450)
#define AF_AE_LEVEL_AFIFO_WRAP_AD1        (AUD_IF_CFG_ADDR + 0x0454)
#define AF_AE_LEVEL_AFIFO_WRAP_AD2        (AUD_IF_CFG_ADDR + 0x0458)
#define AF_AE_LEVEL_AFIFO_WRAP_AD3        (AUD_IF_CFG_ADDR + 0x045C)
#define AF_AE_LEVEL_AFIFO_WRAP_AD4        (AUD_IF_CFG_ADDR + 0x0460)
#define CLKGATE_CTRL                      (AUD_IF_CFG_ADDR + 0x0464)
#define CFG_FORCE_CLK_EN                  (AUD_IF_CFG_ADDR + 0x0468)
#define DMA_REQ_EN                        (AUD_IF_CFG_ADDR + 0x046C)
#define EQ_CLR_UPDATE                     (AUD_IF_CFG_ADDR + 0x0470)
#define PATH_IIS_CLR                      (AUD_IF_CFG_ADDR + 0x0474)
#define AFIFO_STATUS_AP_L                 (AUD_IF_CFG_ADDR + 0x0478)
#define AFIFO_STATUS_AP_R                 (AUD_IF_CFG_ADDR + 0x047C)
#define AFIFO_STATUS_DA0_L                (AUD_IF_CFG_ADDR + 0x0480)
#define AFIFO_STATUS_DA0_R                (AUD_IF_CFG_ADDR + 0x0484)
#define AFIFO_STATUS_DA1_L                (AUD_IF_CFG_ADDR + 0x0488)
#define AFIFO_STATUS_DA1_R                (AUD_IF_CFG_ADDR + 0x048C)
#define AFIFO_STATUS_DA2                  (AUD_IF_CFG_ADDR + 0x0490)
#define AFIFO_STATUS_DA3                  (AUD_IF_CFG_ADDR + 0x0494)
#define AFIFO_STATUS_AR_L                 (AUD_IF_CFG_ADDR + 0x0498)
#define AFIFO_STATUS_AR_R                 (AUD_IF_CFG_ADDR + 0x049C)
#define AFIFO_STATUS_AD0_L                (AUD_IF_CFG_ADDR + 0x04A0)
#define AFIFO_STATUS_AD0_R                (AUD_IF_CFG_ADDR + 0x04A4)
#define AFIFO_STATUS_AD1_L                (AUD_IF_CFG_ADDR + 0x04A8)
#define AFIFO_STATUS_AD1_R                (AUD_IF_CFG_ADDR + 0x04AC)
#define AFIFO_STATUS_AD2_L                (AUD_IF_CFG_ADDR + 0x04B0)
#define AFIFO_STATUS_AD2_R                (AUD_IF_CFG_ADDR + 0x04B4)
#define AFIFO_STATUS_AD3_L                (AUD_IF_CFG_ADDR + 0x04B8)
#define AFIFO_STATUS_AD3_R                (AUD_IF_CFG_ADDR + 0x04BC)
#define AFIFO_STATUS_AD4                  (AUD_IF_CFG_ADDR + 0x04C0)
#define DEBUG_FLAG                        (AUD_IF_CFG_ADDR + 0x04C4)
#define DEBUG_COUNTER_APDA0               (AUD_IF_CFG_ADDR + 0x04C8)
#define DEBUG_COUNTER_MIXERDA             (AUD_IF_CFG_ADDR + 0x04CC)
#define DEBUG_COUNTER_ST_DA0              (AUD_IF_CFG_ADDR + 0x04D0)
#define DEBUG_COUNTER_ST_DA1              (AUD_IF_CFG_ADDR + 0x04D4)

/* AUDIF_DAC_FORMAT_CFG 0x0000 */
#define DAC0_FORMAT                       (0)                       //width:2
#define DAC1_FORMAT                       (4)                       //width:2
#define AP_DAC_FORMAT                     (8)                       //width:2

/* AUDIF_FS_MODE_CFG 0x0004 */
#define AUDIF_WORKING_FS_MODE             (0)                       //width:1

/* AUDIF_DAC_SRC_CFG 0x0008 */
#define DAC0_SRC_SW                       (0)                       //width:1
#define DAC0_SRC_MODE                     (4)                       //width:4
#define DAC1_SRC_SW                       (8)                       //width:1
#define DAC1_SRC_MODE                     (12)                      //width:4
#define AP_DAC_SRC_SW                     (16)                      //width:1
#define AP_DAC_SRC_MODE                   (20)                      //width:4
#define DAC1_BT_SRC_SW                    (24)                      //width:1
#define DAC1_BT_SRC_MODE                  (28)                      //width:2

/* AUDIF_DAC0_DG0_CFG 0x000C */
#define DAC0_DG_EN                        (0)                       //width:1
#define DAC0_DG_L                         (16)                      //width:8
#define DAC0_DG_R                         (24)                      //width:8

/* AUDIF_DAC1_DG0_CFG 0x0010 */
#define DAC1_DG_EN                        (0)                       //width:1
#define DAC1_DG_L                         (16)                      //width:8
#define DAC1_DG_R                         (24)                      //width:8

/* AUDIF_DAC_DG0_STP 0x0014 */
#define DAC_DG_STP                        (0)                       //width:9

/* AUDIF_AP_DG_CFG 0x0018 */
#define DAC_AP_DG_EN                      (0)                       //width:1
#define DAC_AP_DG_L                       (16)                      //width:8
#define DAC_AP_DG_R                       (24)                      //width:8

/* AUDIF_AP_DG_STP 0x001C */
#define DAC_AP_DG_STP                     (0)                       //width:9

/* AUDIF_DAC_MIX0_CFG 0x0020 */
#define DAC0_MIXER0_SW                    (0)                       //width:1
#define DAC0_MIXER0_SEL_L                 (4)                       //width:2
#define DAC0_MIXER0_SEL_R                 (8)                       //width:2
#define DAC1_MIXER0_SW                    (16)                      //width:1
#define DAC1_MIXER0_SEL_L                 (20)                      //width:2
#define DAC1_MIXER0_SEL_R                 (24)                      //width:2

/* AUDIF_DAC_MIX2_CFG 0x0024 */
#define DAC0_MIXER2_SW                    (0)                       //width:1
#define DAC0_MIXER2_SEL_L                 (4)                       //width:2
#define DAC0_MIXER2_SEL_R                 (8)                       //width:2
#define DAC1_MIXER2_SW                    (16)                      //width:1
#define DAC1_MIXER2_SEL_L                 (20)                      //width:2
#define DAC1_MIXER2_SEL_R                 (24)                      //width:2

/* AUDIF_DAC_MIX1_CFG 0x0028 */
#define DAC0_MIXER1_SW                    (0)                       //width:1
#define DAC1_MIXER1_SW                    (4)                       //width:1

/* AUDIF_DAC0_MIX1_DG_CFG0 0x002C */
#define AUDIO0_SPK_VOL_L                  (0)                       //width:14
#define AUDIO0_SPK_VOL_R                  (16)                      //width:14

/* AUDIF_DAC0_MIX1_DG_CFG1 0x0030 */
#define VOICE0_SPK_VOL_L                  (0)                       //width:14
#define VOICE0_SPK_VOL_R                  (16)                      //width:14

/* AUDIF_DAC1_MIX1_DG_CFG0 0x0034 */
#define AUDIO1_SPK_VOL_L                  (0)                       //width:14
#define AUDIO1_SPK_VOL_R                  (16)                      //width:14

/* AUDIF_DAC1_MIX1_DG_CFG1 0x0038 */
#define VOICE1_SPK_VOL_L                  (0)                       //width:14
#define VOICE1_SPK_VOL_R                  (16)                      //width:14

/* AUDIF_DAC_MODULE_SWITCH 0x003C */
#define AUDIO_SW                          (0)                       //width:1
#define DAC0_ADDAP_SEL                    (4)                       //width:1
#define DAC0_EQ4_DG1_EQ2_DG2_SW           (16)                      //width:4
#define DAC0_DG2_SW                       (16)                      //width:1
#define DAC0_EQ2_SW                       (17)                      //width:1
#define DAC0_DG1_SW                       (18)                      //width:1
#define DAC0_EQ4_SW                       (19)                      //width:1
#define DAC1_EQ4_DG1_EQ2_DG2_SW           (20)                      //width:4
#define DAC1_DG2_SW                       (20)                      //width:1
#define DAC1_EQ2_SW                       (21)                      //width:1
#define DAC1_DG1_SW                       (22)                      //width:1
#define DAC1_EQ4_SW                       (23)                      //width:1
#define DAC0_EQ6_SW                       (24)                      //width:1
#define DAC1_EQ6_SW                       (28)                      //width:1

/* AUDIF_DAC_EQ_DG_STP 0x0040 */
#define DAC_EQ_DG_STP                     (0)                       //width:9

/* AUDIF_DAC0_EQ6_COEF0 0x0044 */
#define DAC0_EQ6_H_CFIX1_1                (0)                       //width:16

/* AUDIF_DAC0_EQ6_COEF1 0x0048 */
#define DAC0_EQ6_H_CFIX1_2                (0)                       //width:16
#define DAC0_EQ6_H_CFIX1_3                (16)                      //width:16

/* AUDIF_DAC0_EQ6_COEF2 0x004C */
#define DAC0_EQ6_H_CFIX1_4                (0)                       //width:16
#define DAC0_EQ6_H_CFIX1_5                (16)                      //width:16

/* AUDIF_DAC0_EQ6_COEF3 0x0050 */
#define DAC0_EQ6_H_CFIX1_6                (0)                       //width:16
#define DAC0_EQ6_H_CFIX1_7                (16)                      //width:16

/* AUDIF_DAC0_EQ6_COEF4 0x0054 */
#define DAC0_EQ6_H_CFIX2_1                (0)                       //width:16

/* AUDIF_DAC0_EQ6_COEF5 0x0058 */
#define DAC0_EQ6_H_CFIX2_2                (0)                       //width:16
#define DAC0_EQ6_H_CFIX2_3                (16)                      //width:16

/* AUDIF_DAC0_EQ6_COEF6 0x005C */
#define DAC0_EQ6_H_CFIX2_4                (0)                       //width:16
#define DAC0_EQ6_H_CFIX2_5                (16)                      //width:16

/* AUDIF_DAC0_EQ6_COEF7 0x0060 */
#define DAC0_EQ6_H_CFIX2_6                (0)                       //width:16
#define DAC0_EQ6_H_CFIX2_7                (16)                      //width:16

/* AUDIF_DAC0_EQ6_COEF8 0x0064 */
#define DAC0_EQ6_H_CFIX3_1                (0)                       //width:16

/* AUDIF_DAC0_EQ6_COEF9 0x0068 */
#define DAC0_EQ6_H_CFIX3_2                (0)                       //width:16
#define DAC0_EQ6_H_CFIX3_3                (16)                      //width:16

/* AUDIF_DAC0_EQ6_COEF10 0x006C */
#define DAC0_EQ6_H_CFIX3_4                (0)                       //width:16
#define DAC0_EQ6_H_CFIX3_5                (16)                      //width:16

/* AUDIF_DAC0_EQ6_COEF11 0x0070 */
#define DAC0_EQ6_H_CFIX3_6                (0)                       //width:16
#define DAC0_EQ6_H_CFIX3_7                (16)                      //width:16

/* AUDIF_DAC0_EQ6_COEF12 0x0074 */
#define DAC0_EQ6_H_CFIX4_1                (0)                       //width:16

/* AUDIF_DAC0_EQ6_COEF13 0x0078 */
#define DAC0_EQ6_H_CFIX4_2                (0)                       //width:16
#define DAC0_EQ6_H_CFIX4_3                (16)                      //width:16

/* AUDIF_DAC0_EQ6_COEF14 0x007C */
#define DAC0_EQ6_H_CFIX4_4                (0)                       //width:16
#define DAC0_EQ6_H_CFIX4_5                (16)                      //width:16

/* AUDIF_DAC0_EQ6_COEF15 0x0080 */
#define DAC0_EQ6_H_CFIX4_6                (0)                       //width:16
#define DAC0_EQ6_H_CFIX4_7                (16)                      //width:16

/* AUDIF_DAC0_EQ6_COEF16 0x0084 */
#define DAC0_EQ6_H_CFIX5_1                (0)                       //width:16

/* AUDIF_DAC0_EQ6_COEF17 0x0088 */
#define DAC0_EQ6_H_CFIX5_2                (0)                       //width:16
#define DAC0_EQ6_H_CFIX5_3                (16)                      //width:16

/* AUDIF_DAC0_EQ6_COEF18 0x008C */
#define DAC0_EQ6_H_CFIX5_4                (0)                       //width:16
#define DAC0_EQ6_H_CFIX5_5                (16)                      //width:16

/* AUDIF_DAC0_EQ6_COEF19 0x0090 */
#define DAC0_EQ6_H_CFIX5_6                (0)                       //width:16
#define DAC0_EQ6_H_CFIX5_7                (16)                      //width:16

/* AUDIF_DAC0_EQ6_COEF20 0x0094 */
#define DAC0_EQ6_H_CFIX6_1                (0)                       //width:16

/* AUDIF_DAC0_EQ6_COEF21 0x0098 */
#define DAC0_EQ6_H_CFIX6_2                (0)                       //width:16
#define DAC0_EQ6_H_CFIX6_3                (16)                      //width:16

/* AUDIF_DAC0_EQ6_COEF22 0x009C */
#define DAC0_EQ6_H_CFIX6_4                (0)                       //width:16
#define DAC0_EQ6_H_CFIX6_5                (16)                      //width:16

/* AUDIF_DAC0_EQ6_COEF23 0x00A0 */
#define DAC0_EQ6_H_CFIX6_6                (0)                       //width:16
#define DAC0_EQ6_H_CFIX6_7                (16)                      //width:16

/* AUDIF_DAC0_EQ6_COEF24 0x00A4 */
#define DAC0_EQ6_H_CFIX7                  (0)                       //width:16

/* AUDIF_DAC1_EQ6_COEF0 0x00A8 */
#define DAC1_EQ6_H_CFIX1_1                (0)                       //width:16

/* AUDIF_DAC1_EQ6_COEF1 0x00AC */
#define DAC1_EQ6_H_CFIX1_2                (0)                       //width:16
#define DAC1_EQ6_H_CFIX1_3                (16)                      //width:16

/* AUDIF_DAC1_EQ6_COEF2 0x00B0 */
#define DAC1_EQ6_H_CFIX1_4                (0)                       //width:16
#define DAC1_EQ6_H_CFIX1_5                (16)                      //width:16

/* AUDIF_DAC1_EQ6_COEF3 0x00B4 */
#define DAC1_EQ6_H_CFIX1_6                (0)                       //width:16
#define DAC1_EQ6_H_CFIX1_7                (16)                      //width:16

/* AUDIF_DAC1_EQ6_COEF4 0x00B8 */
#define DAC1_EQ6_H_CFIX2_1                (0)                       //width:16

/* AUDIF_DAC1_EQ6_COEF5 0x00BC */
#define DAC1_EQ6_H_CFIX2_2                (0)                       //width:16
#define DAC1_EQ6_H_CFIX2_3                (16)                      //width:16

/* AUDIF_DAC1_EQ6_COEF6 0x00C0 */
#define DAC1_EQ6_H_CFIX2_4                (0)                       //width:16
#define DAC1_EQ6_H_CFIX2_5                (16)                      //width:16

/* AUDIF_DAC1_EQ6_COEF7 0x00C4 */
#define DAC1_EQ6_H_CFIX2_6                (0)                       //width:16
#define DAC1_EQ6_H_CFIX2_7                (16)                      //width:16

/* AUDIF_DAC1_EQ6_COEF8 0x00C8 */
#define DAC1_EQ6_H_CFIX3_1                (0)                       //width:16

/* AUDIF_DAC1_EQ6_COEF9 0x00CC */
#define DAC1_EQ6_H_CFIX3_2                (0)                       //width:16
#define DAC1_EQ6_H_CFIX3_3                (16)                      //width:16

/* AUDIF_DAC1_EQ6_COEF10 0x00D0 */
#define DAC1_EQ6_H_CFIX3_4                (0)                       //width:16
#define DAC1_EQ6_H_CFIX3_5                (16)                      //width:16

/* AUDIF_DAC1_EQ6_COEF11 0x00D4 */
#define DAC1_EQ6_H_CFIX3_6                (0)                       //width:16
#define DAC1_EQ6_H_CFIX3_7                (16)                      //width:16

/* AUDIF_DAC1_EQ6_COEF12 0x00D8 */
#define DAC1_EQ6_H_CFIX4_1                (0)                       //width:16

/* AUDIF_DAC1_EQ6_COEF13 0x00DC */
#define DAC1_EQ6_H_CFIX4_2                (0)                       //width:16
#define DAC1_EQ6_H_CFIX4_3                (16)                      //width:16

/* AUDIF_DAC1_EQ6_COEF14 0x00E0 */
#define DAC1_EQ6_H_CFIX4_4                (0)                       //width:16
#define DAC1_EQ6_H_CFIX4_5                (16)                      //width:16

/* AUDIF_DAC1_EQ6_COEF15 0x00E4 */
#define DAC1_EQ6_H_CFIX4_6                (0)                       //width:16
#define DAC1_EQ6_H_CFIX4_7                (16)                      //width:16

/* AUDIF_DAC1_EQ6_COEF16 0x00E8 */
#define DAC1_EQ6_H_CFIX5_1                (0)                       //width:16

/* AUDIF_DAC1_EQ6_COEF17 0x00EC */
#define DAC1_EQ6_H_CFIX5_2                (0)                       //width:16
#define DAC1_EQ6_H_CFIX5_3                (16)                      //width:16

/* AUDIF_DAC1_EQ6_COEF18 0x00F0 */
#define DAC1_EQ6_H_CFIX5_4                (0)                       //width:16
#define DAC1_EQ6_H_CFIX5_5                (16)                      //width:16

/* AUDIF_DAC1_EQ6_COEF19 0x00F4 */
#define DAC1_EQ6_H_CFIX5_6                (0)                       //width:16
#define DAC1_EQ6_H_CFIX5_7                (16)                      //width:16

/* AUDIF_DAC1_EQ6_COEF20 0x00F8 */
#define DAC1_EQ6_H_CFIX6_1                (0)                       //width:16

/* AUDIF_DAC1_EQ6_COEF21 0x00FC */
#define DAC1_EQ6_H_CFIX6_2                (0)                       //width:16
#define DAC1_EQ6_H_CFIX6_3                (16)                      //width:16

/* AUDIF_DAC1_EQ6_COEF22 0x0100 */
#define DAC1_EQ6_H_CFIX6_4                (0)                       //width:16
#define DAC1_EQ6_H_CFIX6_5                (16)                      //width:16

/* AUDIF_DAC1_EQ6_COEF23 0x0104 */
#define DAC1_EQ6_H_CFIX6_6                (0)                       //width:16
#define DAC1_EQ6_H_CFIX6_7                (16)                      //width:16

/* AUDIF_DAC1_EQ6_COEF24 0x0108 */
#define DAC1_EQ6_H_CFIX7                  (0)                       //width:16

/* AUDIF_DAC0_EQ4_COEF0 0x010C */
#define DAC0_EQ4_H_CFIX1_1                (0)                       //width:16

/* AUDIF_DAC0_EQ4_COEF1 0x0110 */
#define DAC0_EQ4_H_CFIX1_2                (0)                       //width:16
#define DAC0_EQ4_H_CFIX1_3                (16)                      //width:16

/* AUDIF_DAC0_EQ4_COEF2 0x0114 */
#define DAC0_EQ4_H_CFIX1_4                (0)                       //width:16
#define DAC0_EQ4_H_CFIX1_5                (16)                      //width:16

/* AUDIF_DAC0_EQ4_COEF3 0x0118 */
#define DAC0_EQ4_H_CFIX1_6                (0)                       //width:16
#define DAC0_EQ4_H_CFIX1_7                (16)                      //width:16

/* AUDIF_DAC0_EQ4_COEF4 0x011C */
#define DAC0_EQ4_H_CFIX2_1                (0)                       //width:16

/* AUDIF_DAC0_EQ4_COEF5 0x0120 */
#define DAC0_EQ4_H_CFIX2_2                (0)                       //width:16
#define DAC0_EQ4_H_CFIX2_3                (16)                      //width:16

/* AUDIF_DAC0_EQ4_COEF6 0x0124 */
#define DAC0_EQ4_H_CFIX2_4                (0)                       //width:16
#define DAC0_EQ4_H_CFIX2_5                (16)                      //width:16

/* AUDIF_DAC0_EQ4_COEF7 0x0128 */
#define DAC0_EQ4_H_CFIX2_6                (0)                       //width:16
#define DAC0_EQ4_H_CFIX2_7                (16)                      //width:16

/* AUDIF_DAC0_EQ4_COEF8 0x012C */
#define DAC0_EQ4_H_CFIX3_1                (0)                       //width:16

/* AUDIF_DAC0_EQ4_COEF9 0x130 */
#define DAC0_EQ4_H_CFIX3_2                (0)                       //width:16
#define DAC0_EQ4_H_CFIX3_3                (16)                      //width:16

/* AUDIF_DAC0_EQ4_COEF10 0x0134 */
#define DAC0_EQ4_H_CFIX3_4                (0)                       //width:16
#define DAC0_EQ4_H_CFIX3_5                (16)                      //width:16

/* AUDIF_DAC0_EQ4_COEF11 0x0138 */
#define DAC0_EQ4_H_CFIX3_6                (0)                       //width:16
#define DAC0_EQ4_H_CFIX3_7                (16)                      //width:16

/* AUDIF_DAC0_EQ4_COEF12 0x013C */
#define DAC0_EQ4_H_CFIX4_1                (0)                       //width:16

/* AUDIF_DAC0_EQ4_COEF13 0x0140 */
#define DAC0_EQ4_H_CFIX4_2                 (0)                       //width:16
#define DAC0_EQ4_H_CFIX4_3                 (16)                      //width:16

/* AUDIF_DAC0_EQ4_COEF14 0x0144 */
#define DAC0_EQ4_H_CFIX4_4                (0)                       //width:16
#define DAC0_EQ4_H_CFIX4_5                (16)                      //width:16

/* AUDIF_DAC0_EQ4_COEF15 0x0148 */
#define DAC0_EQ4_H_CFIX4_6                (0)                       //width:16
#define DAC0_EQ4_H_CFIX4_7                (16)                      //width:16

/* AUDIF_DAC0_EQ2_COEF0 0x014C */
#define DAC0_EQ2_H_CFIX1_1                (0)                       //width:16

/* AUDIF_DAC0_EQ2_COEF1 0x0150 */
#define DAC0_EQ2_H_CFIX1_2                (0)                       //width:16
#define DAC0_EQ2_H_CFIX1_3                (16)                      //width:16

/* AUDIF_DAC0_EQ2_COEF2 0x0154 */
#define DAC0_EQ2_H_CFIX1_4                (0)                       //width:16
#define DAC0_EQ2_H_CFIX1_5                (16)                      //width:16

/* AUDIF_DAC0_EQ2_COEF3 0x0158 */
#define DAC0_EQ2_H_CFIX1_6                (0)                       //width:16
#define DAC0_EQ2_H_CFIX1_7                (16)                      //width:16

/* AUDIF_DAC0_EQ2_COEF4 0x015C */
#define DAC0_EQ2_H_CFIX2_1                (0)                       //width:16

/* AUDIF_DAC0_EQ2_COEF5 0x0160 */
#define DAC0_EQ2_H_CFIX2_2                (0)                       //width:16
#define DAC0_EQ2_H_CFIX2_3                (16)                      //width:16

/* AUDIF_DAC0_EQ2_COEF6 0x0164 */
#define DAC0_EQ2_H_CFIX2_4                (0)                       //width:16
#define DAC0_EQ2_H_CFIX2_5                (16)                      //width:16

/* AUDIF_DAC0_EQ2_COEF7 0x0168 */
#define DAC0_EQ2_H_CFIX2_6                (0)                       //width:16
#define DAC0_EQ2_H_CFIX2_7                (16)                      //width:16


/* AUDIF_DAC0_DG1_DG2_L_COEF 0x016C */
#define DAC0_DG1_H_CFIX_L                 (0)                       //width:16
#define DAC0_DG2_H_CFIX_L                 (16)                      //width:16

/* AUDIF_DAC0_DG1_DG2_R_COEF 0x0170 */
#define DAC0_DG1_H_CFIX_R                 (0)                       //width:16
#define DAC0_DG2_H_CFIX_R                 (16)                      //width:16

/* AUDIF_DAC1_EQ4_COEF0 0x0174 */
#define DAC1_EQ4_H_CFIX1_1                (0)                       //width:16

/* AUDIF_DAC1_EQ4_COEF1 0x0178 */
#define DAC1_EQ4_H_CFIX1_2                (0)                       //width:16
#define DAC1_EQ4_H_CFIX1_3                (16)                      //width:16

/* AUDIF_DAC1_EQ4_COEF2 0x017C */
#define DAC1_EQ4_H_CFIX1_4                (0)                       //width:16
#define DAC1_EQ4_H_CFIX1_5                (16)                      //width:16

/* AUDIF_DAC1_EQ4_COEF3 0x0180 */
#define DAC1_EQ4_H_CFIX1_6                (0)                       //width:16
#define DAC1_EQ4_H_CFIX1_7                (16)                      //width:16

/* AUDIF_DAC1_EQ4_COEF4 0x0184 */
#define DAC1_EQ4_H_CFIX2_1                (0)                       //width:16

/* AUDIF_DAC1_EQ4_COEF5 0x0188 */
#define DAC1_EQ4_H_CFIX2_2                (0)                       //width:16
#define DAC1_EQ4_H_CFIX2_3                (16)                      //width:16

/* AUDIF_DAC1_EQ4_COEF6 0x018C */
#define DAC1_EQ4_H_CFIX2_4                (0)                       //width:16
#define DAC1_EQ4_H_CFIX2_5                (16)                      //width:16

/* AUDIF_DAC1_EQ4_COEF7 0x0190 */
#define DAC1_EQ4_H_CFIX2_6                (0)                       //width:16
#define DAC1_EQ4_H_CFIX2_7                (16)                      //width:16

/* AUDIF_DAC1_EQ4_COEF8 0x0194 */
#define DAC1_EQ4_H_CFIX3_1                (0)                       //width:16

/* AUDIF_DAC1_EQ4_COEF9 0x0198 */
#define DAC1_EQ4_H_CFIX3_2                (0)                       //width:16
#define DAC1_EQ4_H_CFIX3_3                (16)                      //width:16

/* AUDIF_DAC1_EQ4_COEF10 0x019C */
#define DAC1_EQ4_H_CFIX3_4                (0)                       //width:16
#define DAC1_EQ4_H_CFIX3_5                (16)                      //width:16

/* AUDIF_DAC1_EQ4_COEF11 0x01A0 */
#define DAC1_EQ4_H_CFIX3_6                (0)                       //width:16
#define DAC1_EQ4_H_CFIX3_7                (16)                      //width:16

/* AUDIF_DAC1_EQ4_COEF12 0x01A4 */
#define DAC1_EQ4_H_CFIX4_1                (0)                       //width:16

/* AUDIF_DAC1_EQ4_COEF13 0x01A8 */
#define DAC1_EQ4_H_CFIX4_2                (0)                       //width:16
#define DAC1_EQ4_H_CFIX4_3                (16)                      //width:16

/* AUDIF_DAC1_EQ4_COEF14 0x01AC */
#define DAC1_EQ4_H_CFIX4_4                (0)                       //width:16
#define DAC1_EQ4_H_CFIX4_5                (16)                      //width:16

/* AUDIF_DAC1_EQ4_COEF15 0x01B0 */
#define DAC1_EQ4_H_CFIX4_6                (0)                       //width:16
#define DAC1_EQ4_H_CFIX4_7                (16)                      //width:16

/* AUDIF_DAC1_EQ2_COEF0 0x01B4 */
#define DAC1_EQ2_H_CFIX1_1                (0)                       //width:16

/* AUDIF_DAC1_EQ2_COEF1 0x01B8 */
#define DAC1_EQ2_H_CFIX1_2                (0)                       //width:16
#define DAC1_EQ2_H_CFIX1_3                (16)                      //width:16

/* AUDIF_DAC1_EQ2_COEF2 0x01BC */
#define DAC1_EQ2_H_CFIX1_4                (0)                       //width:16
#define DAC1_EQ2_H_CFIX1_5                (16)                      //width:16

/* AUDIF_DAC1_EQ2_COEF3 0x01C0 */
#define DAC1_EQ2_H_CFIX1_6                (0)                       //width:16
#define DAC1_EQ2_H_CFIX1_7                (16)                      //width:16

/* AUDIF_DAC1_EQ2_COEF4 0x01C4 */
#define DAC1_EQ2_H_CFIX2_1                 (0)                      //width:16

/* AUDIF_DAC1_EQ2_COEF5 0x01C8 */
#define DAC1_EQ2_H_CFIX2_2                (0)                       //width:16
#define DAC1_EQ2_H_CFIX2_3                (16)                      //width:16

/* AUDIF_DAC1_EQ2_COEF6 0x01CC */
#define DAC1_EQ2_H_CFIX2_4                (0)                       //width:16
#define DAC1_EQ2_H_CFIX2_5                (16)                      //width:16

/* AUDIF_DAC1_EQ2_COEF7 0x01D0 */
#define DAC1_EQ2_H_CFIX2_6                (0)                       //width:16
#define DAC1_EQ2_H_CFIX2_7                (16)                      //width:16

/* AUDIF_DAC1_DG1_DG2_L_COEF 0x01D4 */
#define DAC1_DG1_H_CFIX_L                  (0)                      //width:16
#define DAC1_DG2_H_CFIX_L                  (16)                     //width:16

/* AUDIF_DAC1_DG1_DG2_R_COEF 0x01D8 */
#define DAC1_DG1_H_CFIX_R                  (0)                      //width:16
#define DAC1_DG2_H_CFIX_R                  (16)                     //width:16

/* AUDIF_DAC0_MBDRC_CFG0 0x01DC */
#define DAC0_MBDRC_SW                     (0)                       //width:1
#define DAC0_MBDRC_MULTI_BANDS_SW         (4)                       //width:1
#define DAC0_MBDRC_LOW_PRE_GAIN           (16)                      //width:16

/* AUDIF_DAC0_MBDRC_CFG1 0x01E0 */
#define DAC0_MBDRC_MID_PRE_GAIN           (0)                       //width:16
#define DAC0_MBDRC_HIGH_PRE_GAIN          (16)                      //width:16

/* AUDIF_DAC0_MBDRC_LOW_LP_COEF0 0x01E4 */
#define DAC0_MBDRC_LOW_LP_COEF1           (0)                       //width:24

/* AUDIF_DAC0_MBDRC_LOW_LP_COEF1 0x01E8 */
#define DAC0_MBDRC_LOW_LP_COEF2           (0)                       //width:24

/* AUDIF_DAC0_MBDRC_LOW_LP_COEF2 0x01EC */
#define DAC0_MBDRC_LOW_LP_COEF3           (0)                       //width:24

/* AUDIF_DAC0_MBDRC_LOW_LP_COEF3 0x01F0 */
#define DAC0_MBDRC_LOW_LP_COEF4           (0)                       //width:24

/* AUDIF_DAC0_MBDRC_LOW_LP_COEF4 0x01F4 */
#define DAC0_MBDRC_LOW_LP_COEF5           (0)                       //width:24

/* AUDIF_DAC0_MBDRC_LOW_HP_COEF0 0x01F8 */
#define DAC0_MBDRC_LOW_HP_COEF1           (0)                       //width:24

/* AUDIF_DAC0_MBDRC_LOW_HP_COEF1 0x01FC */
#define DAC0_MBDRC_LOW_HP_COEF2           (0)                       //width:24

/* AUDIF_DAC0_MBDRC_LOW_HP_COEF2 0x0200 */
#define DAC0_MBDRC_LOW_HP_COEF3           (0)                       //width:24

/* AUDIF_DAC0_MBDRC_LOW_HP_COEF3 0x0204 */
#define DAC0_MBDRC_LOW_HP_COEF4           (0)                       //width:24

/* AUDIF_DAC0_MBDRC_LOW_HP_COEF4 0x0208 */
#define DAC0_MBDRC_LOW_HP_COEF5           (0)                       //width:24

/* AUDIF_DAC0_MBDRC_MID_LP_COEF0 0x020C */
#define DAC0_MBDRC_MID_LP_COEF1           (0)                       //width:24

/* AUDIF_DAC0_MBDRC_MID_LP_COEF1 0x0210 */
#define DAC0_MBDRC_MID_LP_COEF2           (0)                       //width:24

/* AUDIF_DAC0_MBDRC_MID_LP_COEF2 0x0214 */
#define DAC0_MBDRC_MID_LP_COEF3           (0)                       //width:24

/* AUDIF_DAC0_MBDRC_MID_LP_COEF3 0x0218 */
#define DAC0_MBDRC_MID_LP_COEF4           (0)                       //width:24

/* AUDIF_DAC0_MBDRC_MID_LP_COEF4 0x021C */
#define DAC0_MBDRC_MID_LP_COEF5           (0)                       //width:24

/* AUDIF_DAC0_MBDRC_MID_HP_COEF0 0x0220 */
#define DAC0_MBDRC_MID_HP_COEF1           (0)                       //width:24

/* AUDIF_DAC0_MBDRC_MID_HP_COEF1 0x0224 */
#define DAC0_MBDRC_MID_HP_COEF2           (0)                       //width:24

/* AUDIF_DAC0_MBDRC_MID_HP_COEF2 0x0228 */
#define DAC0_MBDRC_MID_HP_COEF3           (0)                       //width:24

/* AUDIF_DAC0_MBDRC_MID_HP_COEF3 0x022C */
#define DAC0_MBDRC_MID_HP_COEF4           (0)                       //width:24

/* AUDIF_DAC0_MBDRC_MID_HP_COEF4 0x0230 */
#define DAC0_MBDRC_MID_HP_COEF5           (0)                       //width:24

/* AUDIF_DAC0_MBDRC_LOWDRC_COEF0 0x0234 */
#define DAC0_LOWDRC_DP_T_MODE             (4)                       //width:1
#define DAC0_LOWDRC_DP_T_RISE             (16)                      //width:16

/* AUDIF_DAC0_MBDRC_LOWDRC_COEF1 0x0238 */
#define DAC0_LOWDRC_DP_T_FALL             (0)                       //width:16
#define DAC0_LOWDRC_COMPRESS_LIMIT        (16)                      //width:12

/* AUDIF_DAC0_MBDRC_LOWDRC_COEF2 0x023C */
#define DAC0_LOWDRC_COMPRESS_THRESHOLD    (0)                       //width:12
#define DAC0_LOWDRC_COMPRESS_RATIO        (16)                      //width:16

/* AUDIF_DAC0_MBDRC_LOWDRC_COEF3 0x0240 */
#define DAC0_LOWDRC_COMPRESS_HOLD         (0)                       //width:16
#define DAC0_LOWDRC_COMPRESS_ATTACK_RATE  (16)                      //width:16

/* AUDIF_DAC0_MBDRC_LOWDRC_COEF4 0x0244 */
#define DAC0_LOWDRC_COMPRESS_RELEASE_RATE (0)                       //width:16
#define DAC0_LOWDRC_EXPAND_LIMIT          (16)                      //width:12

/* AUDIF_DAC0_MBDRC_LOWDRC_COEF5 0x0248 */
#define DAC0_LOWDRC_EXPAND_THRESHOLD      (0)                       //width:12
#define DAC0_LOWDRC_EXPAND_RATIO          (16)                      //width:16

/* AUDIF_DAC0_MBDRC_LOWDRC_COEF6 0x024C */
#define DAC0_LOWDRC_EXPAND_HOLD           (0)                       //width:16
#define DAC0_LOWDRC_EXPAND_RELEASE_HOLD   (16)                      //width:16

/* AUDIF_DAC0_MBDRC_LOWDRC_COEF7 0x0250 */
#define DAC0_LOWDRC_EXPAND_ATTACK_RATE    (0)                       //width:16
#define DAC0_LOWDRC_EXPAND_RELEASE_RATE   (16)                      //width:16

/* AUDIF_DAC0_MBDRC_LOWDRC_COEF8 0x0254 */
#define DAC0_LOWDRC_LIMITER               (0)                       //width:30

/* AUDIF_DAC0_MBDRC_MIDDRC_COEF0 0x0258 */
#define DAC0_MIDDRC_DP_T_MODE             (4)                       //width:1
#define DAC0_MIDDRC_DP_T_RISE             (16)                      //width:16

/* AUDIF_DAC0_MBDRC_MIDDRC_COEF1 0x025C */
#define DAC0_MIDDRC_DP_T_FALL             (0)                       //width:16
#define DAC0_MIDDRC_COMPRESS_LIMIT        (16)                      //width:12

/* AUDIF_DAC0_MBDRC_MIDDRC_COEF2 0x0260 */
#define DAC0_MIDDRC_COMPRESS_THRESHOLD    (0)                       //width:12
#define DAC0_MIDDRC_COMPRESS_RATIO        (16)                      //width:16

/* AUDIF_DAC0_MBDRC_MIDDRC_COEF3 0x0264 */
#define DAC0_MIDDRC_COMPRESS_HOLD         (0)                       //width:16
#define DAC0_MIDDRC_COMPRESS_ATTACK_RATE  (16)                      //width:16

/* AUDIF_DAC0_MBDRC_MIDDRC_COEF4 0x0268 */
#define DAC0_MIDDRC_COMPRESS_RELEASE_RATE (0)                       //width:16
#define DAC0_MIDDRC_EXPAND_LIMIT          (16)                      //width:12

/* AUDIF_DAC0_MBDRC_MIDDRC_COEF5 0x026C */
#define DAC0_MIDDRC_EXPAND_THRESHOLD      (0)                       //width:12
#define DAC0_MIDDRC_EXPAND_RATIO          (16)                      //width:16

/* AUDIF_DAC0_MBDRC_MIDDRC_COEF6 0x0270 */
#define DAC0_MIDDRC_EXPAND_HOLD           (0)                       //width:16
#define DAC0_MIDDRC_EXPAND_RELEASE_HOLD   (16)                      //width:16

/* AUDIF_DAC0_MBDRC_MIDDRC_COEF7 0x0274 */
#define DAC0_MIDDRC_EXPAND_ATTACK_RATE    (0)                       //width:16
#define DAC0_MIDDRC_EXPAND_RELEASE_RATE   (16)                      //width:16

/* AUDIF_DAC0_MBDRC_MIDDRC_COEF8 0x0278 */
#define DAC0_MIDDRC_LIMITER               (0)                       //width:30

/* AUDIF_DAC0_MBDRC_HIGHDRC_COEF0 0x027C */
#define DAC0_HIGHDRC_DP_T_MODE            (4)                       //width:1
#define DAC0_HIGHDRC_DP_T_RISE            (16)                      //width:16

/* AUDIF_DAC0_MBDRC_HIGHDRC_COEF1 0x0280 */
#define DAC0_HIGHDRC_DP_T_FALL            (0)                       //width:16
#define DAC0_HIGHDRC_COMPRESS_LIMIT       (16)                      //width:12

/* AUDIF_DAC0_MBDRC_HIGHDRC_COEF2 0x0284 */
#define DAC0_HIGHDRC_COMPRESS_THRESHOLD   (0)                       //width:12
#define DAC0_HIGHDRC_COMPRESS_RATIO       (16)                      //width:16

/* AUDIF_DAC0_MBDRC_HIGHDRC_COEF3 0x0288 */
#define DAC0_HIGHDRC_COMPRESS_HOLD        (0)                       //width:16
#define DAC0_HIGHDRC_COMPRESS_ATTACK_RATE (16)                      //width:16

/* AUDIF_DAC0_MBDRC_HIGHDRC_COEF4 0x028C */
#define DAC0_HIGHDRC_COMPRESS_RELEASE_RATE (0)                       //width:16
#define DAC0_HIGHDRC_EXPAND_LIMIT         (16)                      //width:12

/* AUDIF_DAC0_MBDRC_HIGHDRC_COEF5 0x0290 */
#define DAC0_HIGHDRC_EXPAND_THRESHOLD     (0)                       //width:12
#define DAC0_HIGHDRC_EXPAND_RATIO         (16)                      //width:16

/* AUDIF_DAC0_MBDRC_HIGHDRC_COEF6 0x0294 */
#define DAC0_HIGHDRC_EXPAND_HOLD          (0)                       //width:16
#define DAC0_HIGHDRC_EXPAND_RELEASE_HOLD  (16)                      //width:16

/* AUDIF_DAC0_MBDRC_HIGHDRC_COEF7 0x0298 */
#define DAC0_HIGHDRC_EXPAND_ATTACK_RATE   (0)                       //width:16
#define DAC0_HIGHDRC_EXPAND_RELEASE_RATE  (16)                      //width:16

/* AUDIF_DAC0_MBDRC_HIGHDRC_COEF8 0x029C */
#define DAC0_HIGHDRC_LIMITER              (0)                       //width:30

/* AUDIF_DAC0_MBDRC_POSTDRC_COEF0 0x02A0 */
#define DAC0_POSTDRC_DP_T_MODE            (4)                       //width:1
#define DAC0_POSTDRC_DP_T_RISE            (16)                      //width:16

/* AUDIF_DAC0_MBDRC_POSTDRC_COEF1 0x02A4 */
#define DAC0_POSTDRC_DP_T_FALL            (0)                       //width:16
#define DAC0_POSTDRC_COMPRESS_LIMIT       (16)                      //width:12

/* AUDIF_DAC0_MBDRC_POSTDRC_COEF2 0x02A8 */
#define DAC0_POSTDRC_COMPRESS_THRESHOLD   (0)                       //width:12
#define DAC0_POSTDRC_COMPRESS_RATIO       (16)                      //width:16

/* AUDIF_DAC0_MBDRC_POSTDRC_COEF3 0x02AC */
#define DAC0_POSTDRC_COMPRESS_HOLD        (0)                       //width:16
#define DAC0_POSTDRC_COMPRESS_ATTACK_RATE (16)                      //width:16

/* AUDIF_DAC0_MBDRC_POSTDRC_COEF4 0x02B0 */
#define DAC0_POSTDRC_COMPRESS_RELEASE_RATE (0)                      //width:16
#define DAC0_POSTDRC_EXPAND_LIMIT         (16)                      //width:12

/* AUDIF_DAC0_MBDRC_POSTDRC_COEF5 0x02B4 */
#define DAC0_POSTDRC_EXPAND_THRESHOLD     (0)                       //width:12
#define DAC0_POSTDRC_EXPAND_RATIO         (16)                      //width:16

/* AUDIF_DAC0_MBDRC_POSTDRC_COEF6 0x02B8 */
#define DAC0_POSTDRC_EXPAND_HOLD          (0)                       //width:16
#define DAC0_POSTDRC_EXPAND_RELEASE_HOLD  (16)                      //width:16

/* AUDIF_DAC0_MBDRC_POSTDRC_COEF7 0x02BC */
#define DAC0_POSTDRC_EXPAND_ATTACK_RATE   (0)                       //width:16
#define DAC0_POSTDRC_EXPAND_RELEASE_RATE  (16)                      //width:16

/* AUDIF_DAC0_MBDRC_POSTDRC_COEF8 0x02C0 */
#define DAC0_POSTDRC_LIMITER              (0)                       //width:30

/* AUDIF_DAC1_MBDRC_CFG0 0x02C4 */
#define DAC1_MBDRC_SW                     (0)                       //width:1
#define DAC1_MBDRC_MULTI_BANDS_SW         (4)                       //width:1
#define DAC1_MBDRC_LOW_PRE_GAIN           (16)                      //width:16

/* AUDIF_DAC1_MBDRC_CFG1 0x02C8 */
#define DAC1_MBDRC_MID_PRE_GAIN           (0)                       //width:16
#define DAC1_MBDRC_HIGH_PRE_GAIN          (16)                      //width:16

/* AUDIF_DAC1_MBDRC_LOW_LP_COEF0 0x02CC */
#define DAC1_MBDRC_LOW_LP_COEF1           (0)                       //width:24

/* AUDIF_DAC1_MBDRC_LOW_LP_COEF1 0x02D0 */
#define DAC1_MBDRC_LOW_LP_COEF2           (0)                       //width:24

/* AUDIF_DAC1_MBDRC_LOW_LP_COEF2 0x02D4 */
#define DAC1_MBDRC_LOW_LP_COEF3           (0)                       //width:24

/* AUDIF_DAC1_MBDRC_LOW_LP_COEF3 0x02D8 */
#define DAC1_MBDRC_LOW_LP_COEF4           (0)                       //width:24

/* AUDIF_DAC1_MBDRC_LOW_LP_COEF4 0x02DC */
#define DAC1_MBDRC_LOW_LP_COEF5           (0)                       //width:24

/* AUDIF_DAC1_MBDRC_LOW_HP_COEF0 0x02E0 */
#define DAC1_MBDRC_LOW_HP_COEF1           (0)                       //width:24

/* AUDIF_DAC1_MBDRC_LOW_HP_COEF1 0x02E4 */
#define DAC1_MBDRC_LOW_HP_COEF2           (0)                       //width:24

/* AUDIF_DAC1_MBDRC_LOW_HP_COEF2 0x02E8 */
#define DAC1_MBDRC_LOW_HP_COEF3           (0)                       //width:24

/* AUDIF_DAC1_MBDRC_LOW_HP_COEF3 0x02EC */
#define DAC1_MBDRC_LOW_HP_COEF4           (0)                       //width:24

/* AUDIF_DAC1_MBDRC_LOW_HP_COEF4 0x02F0 */
#define DAC1_MBDRC_LOW_HP_COEF5           (0)                       //width:24

/* AUDIF_DAC1_MBDRC_MID_LP_COEF0 0x02F4 */
#define DAC1_MBDRC_MID_LP_COEF1           (0)                       //width:24

/* AUDIF_DAC1_MBDRC_MID_LP_COEF1 0x02F8 */
#define DAC1_MBDRC_MID_LP_COEF2           (0)                       //width:24

/* AUDIF_DAC1_MBDRC_MID_LP_COEF2 0x02FC */
#define DAC1_MBDRC_MID_LP_COEF3           (0)                       //width:24

/* AUDIF_DAC1_MBDRC_MID_LP_COEF3 0x0300 */
#define DAC1_MBDRC_MID_LP_COEF4           (0)                       //width:24

/* AUDIF_DAC1_MBDRC_MID_LP_COEF4 0x0304 */
#define DAC1_MBDRC_MID_LP_COEF5           (0)                       //width:24

/* AUDIF_DAC1_MBDRC_MID_HP_COEF0 0x0308 */
#define DAC1_MBDRC_MID_HP_COEF1           (0)                       //width:24

/* AUDIF_DAC1_MBDRC_MID_HP_COEF1 0x030C */
#define DAC1_MBDRC_MID_HP_COEF2           (0)                       //width:24

/* AUDIF_DAC1_MBDRC_MID_HP_COEF2 0x0310 */
#define DAC1_MBDRC_MID_HP_COEF3           (0)                       //width:24

/* AUDIF_DAC1_MBDRC_MID_HP_COEF3 0x0314 */
#define DAC1_MBDRC_MID_HP_COEF4           (0)                       //width:24

/* AUDIF_DAC1_MBDRC_MID_HP_COEF4 0x0318 */
#define DAC1_MBDRC_MID_HP_COEF5           (0)                       //width:24

/* AUDIF_DAC1_MBDRC_LOWDRC_COEF0 0x031C */
#define DAC1_LOWDRC_DP_T_MODE             (4)                       //width:1
#define DAC1_LOWDRC_DP_T_RISE             (16)                      //width:16

/* AUDIF_DAC1_MBDRC_LOWDRC_COEF1 0x0320 */
#define DAC1_LOWDRC_DP_T_FALL             (0)                       //width:16
#define DAC1_LOWDRC_COMPRESS_LIMIT        (16)                      //width:12

/* AUDIF_DAC1_MBDRC_LOWDRC_COEF2 0x0324 */
#define DAC1_LOWDRC_COMPRESS_THRESHOLD    (0)                       //width:12
#define DAC1_LOWDRC_COMPRESS_RATIO        (16)                      //width:16

/* AUDIF_DAC1_MBDRC_LOWDRC_COEF3 0x0328 */
#define DAC1_LOWDRC_COMPRESS_HOLD         (0)                       //width:16
#define DAC1_LOWDRC_COMPRESS_ATTACK_RATE  (16)                      //width:16

/* AUDIF_DAC1_MBDRC_LOWDRC_COEF4 0x032C */
#define DAC1_LOWDRC_COMPRESS_RELEASE_RATE (0)                       //width:16
#define DAC1_LOWDRC_EXPAND_LIMIT          (16)                      //width:12

/* AUDIF_DAC1_MBDRC_LOWDRC_COEF5 0x0330 */
#define DAC1_LOWDRC_EXPAND_THRESHOLD      (0)                       //width:12
#define DAC1_LOWDRC_EXPAND_RATIO          (16)                      //width:16

/* AUDIF_DAC1_MBDRC_LOWDRC_COEF6 0x0334 */
#define DAC1_LOWDRC_EXPAND_HOLD           (0)                       //width:16
#define DAC1_LOWDRC_EXPAND_RELEASE_HOLD   (16)                      //width:16

/* AUDIF_DAC1_MBDRC_LOWDRC_COEF7 0x0338 */
#define DAC1_LOWDRC_EXPAND_ATTACK_RATE    (0)                       //width:16
#define DAC1_LOWDRC_EXPAND_RELEASE_RATE   (16)                      //width:16

/* AUDIF_DAC1_MBDRC_LOWDRC_COEF8 0x033C */
#define DAC1_LOWDRC_LIMITER               (0)                       //width:30

/* AUDIF_DAC1_MBDRC_MIDDRC_COEF0 0x0340 */
#define DAC1_MIDDRC_DP_T_MODE             (4)                       //width:1
#define DAC1_MIDDRC_DP_T_RISE             (16)                      //width:16

/* AUDIF_DAC1_MBDRC_MIDDRC_COEF1 0x0344 */
#define DAC1_MIDDRC_DP_T_FALL             (0)                       //width:16
#define DAC1_MIDDRC_COMPRESS_LIMIT        (16)                      //width:12

/* AUDIF_DAC1_MBDRC_MIDDRC_COEF2 0x0348 */
#define DAC1_MIDDRC_COMPRESS_THRESHOLD    (0)                       //width:12
#define DAC1_MIDDRC_COMPRESS_RATIO        (16)                      //width:16

/* AUDIF_DAC1_MBDRC_MIDDRC_COEF3 0x034C */
#define DAC1_MIDDRC_COMPRESS_HOLD         (0)                       //width:16
#define DAC1_MIDDRC_COMPRESS_ATTACK_RATE  (16)                      //width:16

/* AUDIF_DAC1_MBDRC_MIDDRC_COEF4 0x0350 */
#define DAC1_MIDDRC_COMPRESS_RELEASE_RATE (0)                       //width:16
#define DAC1_MIDDRC_EXPAND_LIMIT          (16)                      //width:12

/* AUDIF_DAC1_MBDRC_MIDDRC_COEF5 0x0354 */
#define DAC1_MIDDRC_EXPAND_THRESHOLD      (0)                       //width:12
#define DAC1_MIDDRC_EXPAND_RATIO          (16)                      //width:16

/* AUDIF_DAC1_MBDRC_MIDDRC_COEF6 0x0358 */
#define DAC1_MIDDRC_EXPAND_HOLD           (0)                       //width:16
#define DAC1_MIDDRC_EXPAND_RELEASE_HOLD   (16)                      //width:16

/* AUDIF_DAC1_MBDRC_MIDDRC_COEF7 0x035C */
#define DAC1_MIDDRC_EXPAND_ATTACK_RATE    (0)                       //width:16
#define DAC1_MIDDRC_EXPAND_RELEASE_RATE   (16)                      //width:16

/* AUDIF_DAC1_MBDRC_MIDDRC_COEF8 0x0360 */
#define DAC1_MIDDRC_LIMITER               (0)                       //width:30

/* AUDIF_DAC1_MBDRC_HIGHDRC_COEF0 0x0364 */
#define DAC1_HIGHDRC_DP_T_MODE            (4)                       //width:1
#define DAC1_HIGHDRC_DP_T_RISE            (16)                      //width:16

/* AUDIF_DAC1_MBDRC_HIGHDRC_COEF1 0x0368 */
#define DAC1_HIGHDRC_DP_T_FALL            (0)                       //width:16
#define DAC1_HIGHDRC_COMPRESS_LIMIT       (16)                      //width:12

/* AUDIF_DAC1_MBDRC_HIGHDRC_COEF2 0x036C */
#define DAC1_HIGHDRC_COMPRESS_THRESHOLD   (0)                       //width:12
#define DAC1_HIGHDRC_COMPRESS_RATIO       (16)                      //width:16

/* AUDIF_DAC1_MBDRC_HIGHDRC_COEF3 0x0370 */
#define DAC1_HIGHDRC_COMPRESS_HOLD        (0)                       //width:16
#define DAC1_HIGHDRC_COMPRESS_ATTACK_RATE (16)                      //width:16

/* AUDIF_DAC1_MBDRC_HIGHDRC_COEF4 0x0374 */
#define DAC1_HIGHDRC_COMPRESS_RELEASE_RATE (0)                       //width:16
#define DAC1_HIGHDRC_EXPAND_LIMIT         (16)                      //width:12

/* AUDIF_DAC1_MBDRC_HIGHDRC_COEF5 0x0378 */
#define DAC1_HIGHDRC_EXPAND_THRESHOLD     (0)                       //width:12
#define DAC1_HIGHDRC_EXPAND_RATIO         (16)                      //width:16

/* AUDIF_DAC1_MBDRC_HIGHDRC_COEF6 0x037C */
#define DAC1_HIGHDRC_EXPAND_HOLD          (0)                       //width:16
#define DAC1_HIGHDRC_EXPAND_RELEASE_HOLD  (16)                      //width:16

/* AUDIF_DAC1_MBDRC_HIGHDRC_COEF7 0x0380 */
#define DAC1_HIGHDRC_EXPAND_ATTACK_RATE   (0)                       //width:16
#define DAC1_HIGHDRC_EXPAND_RELEASE_RATE  (16)                      //width:16

/* AUDIF_DAC1_MBDRC_HIGHDRC_COEF8 0x0384 */
#define DAC1_HIGHDRC_LIMITER              (0)                       //width:30

/* AUDIF_DAC1_MBDRC_POSTDRC_COEF0 0x0388 */
#define DAC1_POSTDRC_DP_T_MODE            (4)                       //width:1
#define DAC1_POSTDRC_DP_T_RISE            (16)                      //width:16

/* AUDIF_DAC1_MBDRC_POSTDRC_COEF1 0x038C */
#define DAC1_POSTDRC_DP_T_FALL            (0)                       //width:16
#define DAC1_POSTDRC_COMPRESS_LIMIT       (16)                      //width:12

/* AUDIF_DAC1_MBDRC_POSTDRC_COEF2 0x0390 */
#define DAC1_POSTDRC_COMPRESS_THRESHOLD   (0)                       //width:12
#define DAC1_POSTDRC_COMPRESS_RATIO       (16)                      //width:16

/* AUDIF_DAC1_MBDRC_POSTDRC_COEF3 0x0394 */
#define DAC1_POSTDRC_COMPRESS_HOLD        (0)                       //width:16
#define DAC1_POSTDRC_COMPRESS_ATTACK_RATE (16)                      //width:16

/* AUDIF_DAC1_MBDRC_POSTDRC_COEF4 0x0398 */
#define DAC1_POSTDRC_COMPRESS_RELEASE_RATE (0)                      //width:16
#define DAC1_POSTDRC_EXPAND_LIMIT         (16)                      //width:12

/* AUDIF_DAC1_MBDRC_POSTDRC_COEF5 0x039C */
#define DAC1_POSTDRC_EXPAND_THRESHOLD     (0)                       //width:12
#define DAC1_POSTDRC_EXPAND_RATIO         (16)                      //width:16

/* AUDIF_DAC1_MBDRC_POSTDRC_COEF6 0x03A0 */
#define DAC1_POSTDRC_EXPAND_HOLD          (0)                       //width:16
#define DAC1_POSTDRC_EXPAND_RELEASE_HOLD  (16)                      //width:16

/* AUDIF_DAC1_MBDRC_POSTDRC_COEF7 0x03A4 */
#define DAC1_POSTDRC_EXPAND_ATTACK_RATE   (0)                       //width:16
#define DAC1_POSTDRC_EXPAND_RELEASE_RATE  (16)                      //width:16

/* AUDIF_DAC1_MBDRC_POSTDRC_COEF8 0x03A8 */
#define DAC1_POSTDRC_LIMITER              (0)                       //width:30

/* AUDIF_DAC_LIMITER_THD 0x03AC */
#define LIMITER0_TH_SET                   (0)                       //width:8
#define LIMITER1_TH_SET                   (8)                       //width:8

/* AUDIF_DAC_OUTPUT_CFG 0x03B0 */
#define DAC0_MUX_L                        (0)                       //width:2
#define DAC0_MUX_R                        (4)                       //width:2
#define DAC1_MUX_L                        (8)                       //width:2
#define DAC1_MUX_R                        (12)                      //width:2
#define DAC0_L_ADDST_SEL                  (16)                      //width:2
#define DAC0_R_ADDST_SEL                  (20)                      //width:2
#define DAC1_L_ADDST_SEL                  (24)                      //width:2
#define DAC1_R_ADDST_SEL                  (28)                      //width:2

/* AUDIF_IIS_TX_CFG0 0x03B4 */
#define IIS0_SLOT01_TX_SEL                (0)                       //width:2
#define IIS1_SLOT01_TX_SEL                (4)                       //width:2
#define IIS2_SLOT01_TX_SEL                (8)                       //width:2
#define IIS3_SLOT01_TX_SEL                (12)                      //width:2
#define IIS4_SLOT01_TX_SEL                (16)                      //width:2

/* AUDIF_IIS_TX_CFG1 0x03B8 */
#define IIS0_SLOT23_TX_SEL                (0)                       //width:2
#define IIS1_SLOT23_TX_SEL                (4)                       //width:2
#define IIS2_SLOT23_TX_SEL                (8)                       //width:2
#define IIS3_SLOT23_TX_SEL                (12)                      //width:2
#define IIS4_SLOT23_TX_SEL                (16)                      //width:2

/* AUDIF_IIS_SLOT_EN0 0x03BC */
#define IIS0_SLOT_EN                      (0)                       //width:4
#define IIS1_SLOT_EN                      (8)                       //width:4
#define IIS2_SLOT_EN                      (16)                      //width:4
#define IIS3_SLOT_EN                      (24)                      //width:4

/* AUDIF_IIS_SLOT_EN1 0x03C0 */
#define IIS4_SLOT_EN                      (0)                       //width:44

/* AUDIF_IIS_FORMAT_CFG 0x03C4 */
#define IIS0_FORMAT                       (0)                       //width:1
#define IIS1_FORMAT                       (4)                       //width:1
#define IIS2_FORMAT                       (8)                       //width:1
#define IIS3_FORMAT                       (12)                      //width:1
#define IIS4_FORMAT                       (16)                      //width:1

/* AUDIF_IIS_FORMAT_CFG 0x03C8 */
#define ADC0_L_IIS_IDX_SEL                (0)                       //width:3
#define ADC0_L_IIS_CHN_SEL                (4)                       //width:3
#define ADC0_R_IIS_IDX_SEL                (8)                       //width:3
#define ADC0_R_IIS_CHN_SEL                (12)                      //width:3
#define ADC1_L_IIS_IDX_SEL                (16)                      //width:3
#define ADC1_L_IIS_CHN_SEL                (20)                      //width:3
#define ADC1_R_IIS_IDX_SEL                (24)                      //width:3
#define ADC1_R_IIS_CHN_SEL                (28)                      //width:3

/* AUDIF_IIS_FORMAT_CFG 0x03CC */
#define ADC2_L_IIS_IDX_SEL                (0)                       //width:3
#define ADC2_L_IIS_CHN_SEL                (4)                       //width:3
#define ADC2_R_IIS_IDX_SEL                (8)                       //width:3
#define ADC2_R_IIS_CHN_SEL                (12)                      //width:3
#define ADC3_L_IIS_IDX_SEL                (16)                      //width:3
#define ADC3_L_IIS_CHN_SEL                (20)                      //width:3
#define ADC3_R_IIS_IDX_SEL                (24)                      //width:3
#define ADC3_R_IIS_CHN_SEL                (28)                      //width:3

/* AUDIF_IIS_FORMAT_CFG 0x03D0 */
#define ADC4_IIS_IDX_SEL                  (0)                       //width:3
#define ADC4_IIS_CHN_SEL                  (4)                       //width:3

/* AUDIF_ADC_MUX_CFG 0x03D4 */
#define ADC0_DATA_SEL                     (0)                       //width:3
#define ADC1_DATA_SEL                     (4)                       //width:3
#define ADC2_DATA_SEL                     (8)                       //width:3
#define ADC3_DATA_SEL                     (12)                      //width:3

/* AUDIF_ST0_CFG0 0x03D8 */
#define ST0_EN                            (0)                       //width:1
#define ST0_MUX_AD_SEL                    (4)                       //width:2
#define ST0_MUX_CHN_SEL                   (8)                       //width:2
#define ST0_HPF_EN                        (12)                      //width:1
#define ST0_HPF_N                         (16)                      //width:4
#define ST0_NG_EN                         (24)                      //width:1

/* AUDIF_ST0_CFG1 0x03DC */
#define ST0_NG_OPEN_T                     (0)                       //width:24

/* AUDIF_ST0_CFG2 0x03E0 */
#define ST0_NG_COLSE_T                    (0)                       //width:24

/* AUDIF_ST0_CFG3 0x03E4 */
#define ST0_NG_RATIO_CUT                  (0)                       //width:24
#define ST0_DG                            (24)                      //width:8

/* AUDIF_ST1_CFG0 0x03E8 */
#define ST1_EN                            (0)                       //width:1
#define ST1_MUX_AD_SEL                    (4)                       //width:2
#define ST1_MUX_CHN_SEL                   (8)                       //width:2
#define ST1_HPF_EN                        (12)                      //width:1
#define ST1_HPF_N                         (16)                      //width:4
#define ST1_NG_EN                         (24)                      //width:1

/* AUDIF_ST1_CFG1 0x03EC */
#define ST1_NG_OPEN_T                     (0)                       //width:24

/* AUDIF_ST1_CFG2 0x03F0 */
#define ST1_NG_COLSE_T                    (0)                       //width:24

/* AUDIF_ST1_CFG3 0x03F4 */
#define ST1_NG_RATIO_CUT                  (0)                       //width:24
#define ST1_DG                            (24)                      //width:8

/* AUDIF_ST_DG_STP 0x03F8 */
#define ST_DG_STP                         (0)                       //width:9

/* AUDIF_ADC_SRC_CFG0 0x03FC */
#define ADC0_SRC_SW                       (0)                       //width:1
#define ADC0_SRC_MODE                     (4)                       //width:4
#define ADC1_SRC_SW                       (8)                       //width:1
#define ADC1_SRC_MODE                     (12)                      //width:4
#define ADC1_BT_SRC_SW                    (16)                      //width:1
#define ADC1_BT_SRC_MODE                  (20)                      //width:2
#define ADC2_SRC_SW                       (24)                      //width:1
#define ADC2_SRC_MODE                     (28)                      //width:4

/* AUDIF_ADC_SRC_CFG1 0x0400 */
#define ADC3_SRC_SW                       (0)                       //width:1
#define ADC3_SRC_MODE                     (4)                       //width:4

/* AUDIF_ADC_DG_STP 0x0404 */
#define ADC_DG_STP                        (0)                       //width:9

/* AUDIF_ADC0_HPF_CFG 0x0408 */
#define ADC0_HPF_EN                       (0)                       //width:1
#define ADC0_L_HPF_N                      (16)                      //width:4
#define ADC0_R_HPF_N                      (24)                      //width:4

/* AUDIF_ADC0_DG_CFG 0x040C */
#define ADC0_DG_EN                        (0)                       //width:1
#define ADC0_L_DG                         (16)                      //width:8
#define ADC0_R_DG                         (24)                      //width:8

/* AUDIF_ADC1_HPF_CFG 0x0410 */
#define ADC1_HPF_EN                       (0)                       //width:1
#define ADC1_L_HPF_N                      (16)                      //width:4
#define ADC1_R_HPF_N                      (24)                      //width:4

/* AUDIF_ADC1_DG_CFG 0x0414 */
#define ADC1_DG_EN                        (0)                       //width:1
#define ADC1_L_DG                         (16)                      //width:8
#define ADC1_R_DG                         (24)                      //width:8

/* AUDIF_ADC2_HPF_CFG 0x0418 */
#define ADC2_HPF_EN                       (0)                       //width:1
#define ADC2_L_HPF_N                      (16)                      //width:4
#define ADC2_R_HPF_N                      (24)                      //width:4

/* AUDIF_ADC2_DG_CFG 0x041C */
#define ADC2_DG_EN                        (0)                       //width:1
#define ADC2_L_DG                         (16)                      //width:8
#define ADC2_R_DG                         (24)                      //width:8

/* AUDIF_ADC3_HPF_CFG 0x0420 */
#define ADC3_HPF_EN                       (0)                       //width:1
#define ADC3_L_HPF_N                      (16)                      //width:4
#define ADC3_R_HPF_N                      (24)                      //width:4

/* AUDIF_ADC3_DG_CFG 0x0424 */
#define ADC3_DG_EN                        (0)                       //width:1
#define ADC3_L_DG                         (16)                      //width:8
#define ADC3_R_DG                         (24)                      //width:8

/* AUDIF_AR_CFG 0x0428 */
#define AR_MUX_L                          (0)                       //width:3
#define AR_MUX_R                          (4)                       //width:3
#define AR_SRC_SW                         (8)                       //width:1
#define AR_SRC_MODE                       (12)                      //width:4

/* FULL_EMPTY_INTR_MASK 0x042C */
#define FULL_AP_L_MASK                    (0)                       //width:1
#define FULL_AP_R_MASK                    (1)                       //width:1
#define FULL_DA0_L_MASK                   (4)                       //width:1
#define FULL_DA0_R_MASK                   (5)                       //width:1
#define FULL_DA1_L_MASK                   (6)                       //width:1
#define FULL_DA1_R_MASK                   (7)                       //width:1
#define FULL_DA2_L_MASK                   (8)                       //width:1
#define FULL_DA2_R_MASK                   (9)                       //width:1
#define EMPTY_AR_L_MASK                   (12)                      //width:1
#define EMPTY_AR_R_MASK                   (13)                      //width:1
#define EMPTY_AD0_L_MASK                  (16)                      //width:1
#define EMPTY_AD0_R_MASK                  (17)                      //width:1
#define EMPTY_AD1_L_MASK                  (18)                      //width:1
#define EMPTY_AD1_R_MASK                  (19)                      //width:1
#define EMPTY_AD2_L_MASK                  (20)                      //width:1
#define EMPTY_AD2_R_MASK                  (21)                      //width:1
#define EMPTY_AD3_L_MASK                  (22)                      //width:1
#define EMPTY_AD3_R_MASK                  (23)                      //width:1
#define EMPTY_AD4_MASK                    (24)                      //width:1

/* AFULL_AEMPTY_INTR_MASK 0x0430 */
#define AEMPTY_AP_L_MASK                  (0)                       //width:1
#define AEMPTY_AP_R_MASK                  (1)                       //width:1
#define AEMPTY_DA0_L_MASK                 (4)                       //width:1
#define AEMPTY_DA0_R_MASK                 (5)                       //width:1
#define AEMPTY_DA1_L_MASK                 (6)                       //width:1
#define AEMPTY_DA1_R_MASK                 (7)                       //width:1
#define AEMPTY_DA2_MASK                   (8)                       //width:1
#define AEMPTY_DA3_MASK                   (9)                       //width:1
#define AFULL_AR_L_MASK                   (12)                      //width:1
#define AFULL_AR_R_MASK                   (13)                      //width:1
#define AFULL_AD0_L_MASK                  (16)                      //width:1
#define AFULL_AD0_R_MASK                  (17)                      //width:1
#define AFULL_AD1_L_MASK                  (18)                      //width:1
#define AFULL_AD1_R_MASK                  (19)                      //width:1
#define AFULL_AD2_L_MASK                  (20)                      //width:1
#define AFULL_AD2_R_MASK                  (21)                      //width:1
#define AFULL_AD3_L_MASK                  (22)                      //width:1
#define AFULL_AD3_R_MASK                  (23)                      //width:1
#define AFULL_AD4_MASK                    (24)                      //width:1

/* AD_FIFO_ENABLE 0x0434 */
#define AR_FIFO_ENABLE                    (0)                       //width:1
#define AD0_FIFO_ENABLE                   (4)                       //width:1
#define AD1_FIFO_ENABLE                   (5)                       //width:1
#define AD2_FIFO_ENABLE                   (6)                       //width:1
#define AD3_FIFO_ENABLE                   (7)                       //width:1
#define AD4_FIFO_ENABLE                   (8)                       //width:1

/* AF_AE_LEVEL_AFIFO_WRAP_AP 0x0438 */
#define AF_LEVEL_AFIFO_WRAP_AP            (0)                       //width:10
#define AE_LEVEL_AFIFO_WRAP_AP            (16)                      //width:10

/* AF_AE_LEVEL_AFIFO_WRAP_DA0 0x043C */
#define AF_LEVEL_AFIFO_WRAP_DA0           (0)                       //width:10
#define AE_LEVEL_AFIFO_WRAP_DA0           (16)                      //width:10

/* AF_AE_LEVEL_AFIFO_WRAP_DA1 0x0440 */
#define AF_LEVEL_AFIFO_WRAP_DA1           (0)                       //width:10
#define AE_LEVEL_AFIFO_WRAP_DA1           (16)                      //width:10

/* AF_AE_LEVEL_AFIFO_WRAP_DA2 0x0444 */
#define AF_LEVEL_AFIFO_WRAP_DA2           (0)                       //width:10
#define AE_LEVEL_AFIFO_WRAP_DA2           (16)                      //width:10

/* AF_AE_LEVEL_AFIFO_WRAP_DA3 0x0448 */
#define AF_LEVEL_AFIFO_WRAP_DA3           (0)                       //width:10
#define AE_LEVEL_AFIFO_WRAP_DA3           (16)                      //width:10

/* AF_AE_LEVEL_AFIFO_WRAP_AR 0x044C */
#define AF_LEVEL_AFIFO_WRAP_AR            (0)                       //width:10
#define AE_LEVEL_AFIFO_WRAP_AR            (16)                      //width:10

/* AF_AE_LEVEL_AFIFO_WRAP_AD0 0x0450 */
#define AF_LEVEL_AFIFO_WRAP_AD0           (0)                       //width:10
#define AE_LEVEL_AFIFO_WRAP_AD0           (16)                      //width:10

/* AF_AE_LEVEL_AFIFO_WRAP_AD1 0x0454 */
#define AF_LEVEL_AFIFO_WRAP_AD1           (0)                       //width:10
#define AE_LEVEL_AFIFO_WRAP_AD1           (16)                      //width:10

/* AF_AE_LEVEL_AFIFO_WRAP_AD2 0x0458 */
#define AF_LEVEL_AFIFO_WRAP_AD2           (0)                       //width:10
#define AE_LEVEL_AFIFO_WRAP_AD2           (16)                      //width:10

/* AF_AE_LEVEL_AFIFO_WRAP_AD3 0x045C */
#define AF_LEVEL_AFIFO_WRAP_AD3           (0)                       //width:10
#define AE_LEVEL_AFIFO_WRAP_AD3           (16)                      //width:10

/* AF_AE_LEVEL_AFIFO_WRAP_AD4 0x0460 */
#define AF_LEVEL_AFIFO_WRAP_AD4           (0)                       //width:10
#define AE_LEVEL_AFIFO_WRAP_AD4           (16)                      //width:10

/* CLKGATE_CTRL 0x0464 */
#define AUDIF_CKGATE_EN                   (0)                       //width:1
#define AUDIF_CKGATE_AP                   (0)                       //width:1
#define AUDIF_CKGATE_DA0                  (4)                       //width:1
#define AUDIF_CKGATE_DA1                  (5)                       //width:1
#define AUDIF_CKGATE_DA2                  (6)                       //width:1
#define AUDIF_CKGATE_DA3                  (7)                       //width:1
#define AUDIF_CKGATE_AR                   (8)                       //width:1
#define AUDIF_CKGATE_AD0                  (12)                      //width:1
#define AUDIF_CKGATE_AD1                  (13)                      //width:1
#define AUDIF_CKGATE_AD2                  (14)                      //width:1
#define AUDIF_CKGATE_AD3                  (15)                      //width:1
#define AUDIF_CKGATE_AD4                  (16)                      //width:1

/* CFG_FORCE_CLK_EN 0x0468 */
#define CFG_FORCE_CLK_EN_BIT              (0)                       //width:1    0:CLK NOT FORCE EN 1:FORCE EN    only btsrc and path_clr use, default 0,low power

/* DMA_REQ_EN 0x046C */
#define DMA_REQ_EN_BIT                    (0)                       //width:1    0:DMA FUNC NOT WORK 1:DMA FUNC WORK    DMA interrupt use

/* EQ_CLR_UPDATE 0x0470 */
#define EQ4_CLR_DA0                       (0)                       //width:1
#define EQ4_CLR_DA1                       (1)                       //width:1
#define EQ4_REG_UPDATE_DA0                (4)                       //width:1
#define EQ4_REG_UPDATE_DA1                (5)                       //width:1
#define EQ2_CLR_DA0                       (8)                       //width:1
#define EQ2_CLR_DA1                       (9)                       //width:1
#define EQ2_REG_UPDATE_DA0                (12)                      //width:1
#define EQ2_REG_UPDATE_DA1                (13)                      //width:1
#define EQ6_CLR_DA0                       (16)                      //width:1
#define EQ6_CLR_DA1                       (17)                      //width:1
#define EQ6_REG_UPDATE_DA0                (20)                      //width:1
#define EQ6_REG_UPDATE_DA1                (21)                      //width:1

/* PATH_IIS_CLR 0x0474 */
#define PATH_CLR_AP                       (0)                       //width:1
#define PATH_CLR_DA0                      (4)                       //width:1
#define PATH_CLR_DA1                      (5)                       //width:1
#define PATH_CLR_DA2                      (6)                       //width:1
#define PATH_CLR_DA3                      (7)                       //width:1
#define PATH_CLR_AR                       (8)                       //width:1
#define PATH_CLR_AD0                      (12)                      //width:1
#define PATH_CLR_AD1                      (13)                      //width:1
#define PATH_CLR_AD2                      (14)                      //width:1
#define PATH_CLR_AD3                      (15)                      //width:1
#define PATH_CLR_AD4                      (16)                      //width:1
#define IIS10_CLR                         (20)                      //width:1
#define IIS11_CLR                         (21)                      //width:1
#define IIS12_CLR                         (22)                      //width:1
#define IIS13_CLR                         (23)                      //width:1
#define IIS14_CLR                         (24)                      //width:1
#define DA_BTSRC_CLR                      (28)                      //width:1
#define AD_BTSRC_CLR                      (28)                      //width:1

/* AFIFO_STATUS_AP_L 0x0478 */
#define RAM_WADDR_AP_L                    (0)                       //width:9
#define RAM_RADDR_AP_L                    (9)                       //width:9
#define RAM_WATER_LINE_AP_L               (18)                      //width:10
#define AFIFO_EMPTY_AP_L                  (28)                      //width:1
#define RAM_AE_AP_L                       (29)                      //width:1
#define RAM_AF_AP_L                       (30)                      //width:1
#define RAM_FULL_AP_L                     (31)                      //width:1

/* AFIFO_STATUS_AP_R 0x047C */
#define RAM_WADDR_AP_R                    (0)                       //width:9
#define RAM_RADDR_AP_R                    (9)                       //width:9
#define RAM_WATER_LINE_AP_R               (18)                      //width:10
#define AFIFO_EMPTY_AP_R                  (28)                      //width:1
#define RAM_AE_AP_R                       (29)                      //width:1
#define RAM_AF_AP_R                       (30)                      //width:1
#define RAM_FULL_AP_R                     (31)                      //width:1

/* AFIFO_STATUS_DA0_L 0x0480 */
#define RAM_WADDR_DA0_L                   (0)                       //width:9
#define RAM_RADDR_DA0_L                   (9)                       //width:9
#define RAM_WATER_LINE_DA0_L              (18)                      //width:10
#define AFIFO_EMPTY_DA0_L                 (28)                      //width:1
#define RAM_AE_DA0_L                      (29)                      //width:1
#define RAM_AF_DA0_L                      (30)                      //width:1
#define RAM_FULL_DA0_L                    (31)                      //width:1

/* AFIFO_STATUS_DA0_R 0x0484 */
#define RAM_WADDR_DA0_R                   (0)                       //width:9
#define RAM_RADDR_DA0_R                   (9)                       //width:9
#define RAM_WATER_LINE_DA0_R              (18)                      //width:10
#define AFIFO_EMPTY_DA0_R                 (28)                      //width:1
#define RAM_AE_DA0_R                      (29)                      //width:1
#define RAM_AF_DA0_R                      (30)                      //width:1
#define RAM_FULL_DA0_R                    (31)                      //width:1

/* AFIFO_STATUS_DA1_L 0x0488 */
#define RAM_WADDR_DA1_L                   (0)                       //width:9
#define RAM_RADDR_DA1_L                   (9)                       //width:9
#define RAM_WATER_LINE_DA1_L              (18)                      //width:10
#define AFIFO_EMPTY_DA1_L                 (28)                      //width:1
#define RAM_AE_DA1_L                      (29)                      //width:1
#define RAM_AF_DA1_L                      (30)                      //width:1
#define RAM_FULL_DA1_L                    (31)                      //width:1

/* AFIFO_STATUS_DA1_R 0x048C */
#define RAM_WADDR_DA1_R                   (0)                       //width:9
#define RAM_RADDR_DA1_R                   (9)                       //width:9
#define RAM_WATER_LINE_DA1_R              (18)                      //width:10
#define AFIFO_EMPTY_DA1_R                 (28)                      //width:1
#define RAM_AE_DA1_R                      (29)                      //width:1
#define RAM_AF_DA1_R                      (30)                      //width:1
#define RAM_FULL_DA1_R                    (31)                      //width:1

/* AFIFO_STATUS_DA2 0x0490 */
#define RAM_WADDR_DA2                     (0)                       //width:9
#define RAM_RADDR_DA2                     (9)                       //width:9
#define RAM_WATER_LINE_DA2                (18)                      //width:10
#define AFIFO_EMPTY_DA2                   (28)                      //width:1
#define RAM_AE_DA2                        (29)                      //width:1
#define RAM_AF_DA2                        (30)                      //width:1
#define RAM_FULL_DA2                      (31)                      //width:1

/* AFIFO_STATUS_DA3 0x0494 */
#define RAM_WADDR_DA3                     (0)                       //width:9
#define RAM_RADDR_DA3                     (9)                       //width:9
#define RAM_WATER_LINE_DA3                (18)                      //width:10
#define AFIFO_EMPTY_DA3                   (28)                      //width:1
#define RAM_AE_DA3                        (29)                      //width:1
#define RAM_AF_DA3                        (30)                      //width:1
#define RAM_FULL_DA3                      (31)                      //width:1

/* AFIFO_STATUS_AR_L 0x0498 */
#define RAM_WADDR_AR_L                    (0)                       //width:9
#define RAM_RADDR_AR_L                    (9)                       //width:9
#define RAM_WATER_LINE_AR_L               (18)                      //width:10
#define RAM_EMPTY_AR_L                    (28)                      //width:1
#define RAM_AE_AP_L                       (29)                      //width:1
#define RAM_AF_AP_L                       (30)                      //width:1
#define AFIFO_FULL_AP_L                   (31)                      //width:1

/* AFIFO_STATUS_AR_R 0x049C */
#define RAM_WADDR_AR_R                    (0)                       //width:9
#define RAM_RADDR_AR_R                    (9)                       //width:9
#define RAM_WATER_LINE_AR_R               (18)                      //width:10
#define RAM_EMPTY_AR_R                    (28)                      //width:1
#define RAM_AE_AR_R                       (29)                      //width:1
#define RAM_AF_AR_R                       (30)                      //width:1
#define AFIFO_FULL_AR_R                   (31)                      //width:1


/* AFIFO_STATUS_AD0_L 0x04A0 */
#define RAM_WADDR_AD0_L                   (0)                       //width:9
#define RAM_RADDR_AD0_L                   (9)                       //width:9
#define RAM_WATER_LINE_AD0_L              (18)                      //width:10
#define RAM_EMPTY_AD0_L                   (28)                      //width:1
#define RAM_AE_AD0_L                      (29)                      //width:1
#define RAM_AF_AD0_L                      (30)                      //width:1
#define AFIFO_FULL_AD0_L                  (31)                      //width:1

/* AFIFO_STATUS_AD0_R 0x04A4 */
#define RAM_WADDR_AD0_R                   (0)                       //width:9
#define RAM_RADDR_AD0_R                   (9)                       //width:9
#define RAM_WATER_LINE_AD0_R              (18)                      //width:10
#define RAM_EMPTY_AD0_R                   (28)                      //width:1
#define RAM_AE_AD0_R                      (29)                      //width:1
#define RAM_AF_AD0_R                      (30)                      //width:1
#define AFIFO_FULL_AD0_R                  (31)                      //width:1

/* AFIFO_STATUS_AD1_L 0x04A8 */
#define RAM_WADDR_AD1_L                   (0)                       //width:9
#define RAM_RADDR_AD1_L                   (9)                       //width:9
#define RAM_WATER_LINE_AD1_L              (18)                      //width:10
#define RAM_EMPTY_AD1_L                   (28)                      //width:1
#define RAM_AE_AD1_L                      (29)                      //width:1
#define RAM_AF_AD1_L                      (30)                      //width:1
#define AFIFO_FULL_AD1_L                  (31)                      //width:1

/* AFIFO_STATUS_AD1_R 0x04AC */
#define RAM_WADDR_AD1_R                   (0)                       //width:9
#define RAM_RADDR_AD1_R                   (9)                       //width:9
#define RAM_WATER_LINE_AD1_R              (18)                      //width:10
#define RAM_EMPTY_AD1_R                   (28)                      //width:1
#define RAM_AE_AD1_R                      (29)                      //width:1
#define RAM_AF_AD1_R                      (30)                      //width:1
#define AFIFO_FULL_AD1_R                  (31)                      //width:1

/* AFIFO_STATUS_AD2_L 0x04B0*/
#define RAM_WADDR_AD2_L                   (0)                       //width:9
#define RAM_RADDR_AD2_L                   (9)                       //width:9
#define RAM_WATER_LINE_AD2_L              (18)                      //width:10
#define RAM_EMPTY_AD2_L                   (28)                      //width:1
#define RAM_AE_AD2_L                      (29)                      //width:1
#define RAM_AF_AD2_L                      (30)                      //width:1
#define AFIFO_FULL_AD2_L                  (31)                      //width:1

/* AFIFO_STATUS_AD2_R 0x04B4 */
#define RAM_WADDR_AD2_R                   (0)                       //width:9
#define RAM_RADDR_AD2_R                   (9)                       //width:9
#define RAM_WATER_LINE_AD2_R              (18)                      //width:10
#define RAM_EMPTY_AD2_R                   (28)                      //width:1
#define RAM_AE_AD2_R                      (29)                      //width:1
#define RAM_AF_AD2_R                      (30)                      //width:1
#define AFIFO_FULL_AD2_R                  (31)                      //width:1

/* AFIFO_STATUS_AD3_L 0x04B8 */
#define RAM_WADDR_AD3_L                   (0)                       //width:9
#define RAM_RADDR_AD3_L                   (9)                       //width:9
#define RAM_WATER_LINE_AD3_L              (18)                      //width:10
#define RAM_EMPTY_AD3_L                   (28)                      //width:1
#define RAM_AE_AD3_L                      (29)                      //width:1
#define RAM_AF_AD3_L                      (30)                      //width:1
#define AFIFO_FULL_AD3_L                  (31)                      //width:1

/* AFIFO_STATUS_AD3_R 0x04BC */
#define RAM_WADDR_AD3_R                   (0)                       //width:9
#define RAM_RADDR_AD3_R                   (9)                       //width:9
#define RAM_WATER_LINE_AD3_R              (18)                      //width:10
#define RAM_EMPTY_AD3_R                   (28)                      //width:1
#define RAM_AE_AD3_R                      (29)                      //width:1
#define RAM_AF_AD3_R                      (30)                      //width:1
#define AFIFO_FULL_AD3_R                  (31)                      //width:1

/* AFIFO_STATUS_AD4 0x04C0 */
#define RAM_WADDR_AD4                     (0)                       //width:9
#define RAM_RADDR_AD4                     (9)                       //width:9
#define RAM_WATER_LINE_AD4                (18)                      //width:10
#define RAM_EMPTY_AD4                     (28)                      //width:1
#define RAM_AE_AD4                        (29)                      //width:1
#define RAM_AF_AD4                        (30)                      //width:1
#define AFIFO_FULL_AD4                    (31)                      //width:1

/* DEBUG_FLAG 0x04C4 */
#define RING_BUFFER_OVERFLOW_AR_L         (0)                       //width:1
#define RING_BUFFER_OVERFLOW_AR_R         (1)                       //width:1
#define RING_BUFFER_OVERFLOW_AD0_L        (4)                       //width:1
#define RING_BUFFER_OVERFLOW_AD0_R        (5)                       //width:1
#define RING_BUFFER_OVERFLOW_AD1_L        (8)                       //width:1
#define RING_BUFFER_OVERFLOW_AD1_R        (9)                       //width:1
#define RING_BUFFER_OVERFLOW_AD2_L        (12)                      //width:1
#define RING_BUFFER_OVERFLOW_AD2_R        (13)                      //width:1
#define RING_BUFFER_OVERFLOW_AD3_L        (16)                      //width:1
#define RING_BUFFER_OVERFLOW_AD3_R        (17)                      //width:1
#define RING_BUFFER_OVERFLOW_AD4          (20)                      //width:1

/* DEBUG_COUNTER_APDA0 0x04C8 */
#define APDA0_DA0_FAST_NUM                (0)                       //width:16
#define APDA0_AP_FAST_NUM                 (16)                      //width:16

/* DEBUG_COUNTER_MIXERDA 0x04CC */
#define MIXDA_DA0_FAST_NUM                (0)                       //width:16
#define MIXDA_DA1_FAST_NUM                (16)                      //width:16

/* DEBUG_COUNTER_ST_DA0 0x04D0 */
#define ST_LOST_DATA_NUM_DA0              (0)                       //width:16
#define ST_DATA_DLY_NUM_DA0               (16)                      //width:16

/* DEBUG_COUNTER_ST_DA1 0x04D4 */
#define ST_LOST_DATA_NUM_DA1              (0)                       //width:16
#define ST_DATA_DLY_NUM_DA1               (16)                      //width:16


/****************************************************************************************************
 *AUDIF IIS Definitions
 ****************************************************************************************************/
#define AUDIF_IIS_BASE_ADDR		(AUD_IF_BASE_ADDR)

#define AUDIF_IIS0_BASE_ADDR	(AUDIF_IIS_BASE_ADDR + 0x1000)
#define AUDIF_IIS1_BASE_ADDR	(AUDIF_IIS_BASE_ADDR + 0x1800)
#define AUDIF_IIS2_BASE_ADDR	(AUDIF_IIS_BASE_ADDR + 0x2000)
#define AUDIF_IIS3_BASE_ADDR	(AUDIF_IIS_BASE_ADDR + 0x2800)
#define AUDIF_IIS4_BASE_ADDR	(AUDIF_IIS_BASE_ADDR + 0x3000)

/* AUDIF IIS register list*/

#define AUDIF_IIS_IIS_ENA                 (0x00)
#define AUDIF_IIS_RX_ENA                  (0x04)
#define AUDIF_IIS_TX_ENA                  (0x08)
#define AUDIF_IIS_CLK_ENA                 (0x0C)
#define AUDIF_IIS_CLK_CFG                 (0x10)
#define AUDIF_IIS_RX_FIFO_RESET           (0x14)
#define AUDIF_IIS_TX_FIFO_RESET           (0x18)
#define AUDIF_IIS_STS                     (0x1C)

#define AUDIF_IIS_LEFT_RX_CHN0_FIFO       (0x20)
#define AUDIF_IIS_LEFT_TX_CHN0_FIFO       (0x20)
#define AUDIF_IIS_RIGHT_RX_CHN0_FIFO      (0x24)
#define AUDIF_IIS_RIGHT_TX_CHN0_FIFO      (0x24)
#define AUDIF_IIS_RX_ENABLE_CHN0          (0x28)
#define AUDIF_IIS_TX_ENABLE_CHN0          (0x2C)
#define AUDIF_IIS_RX_CFG_CHN0             (0x30)
#define AUDIF_IIS_TX_CFG_CHN0             (0x34)
#define AUDIF_IIS_INT_STA_CHN0            (0x38)
#define AUDIF_IIS_ISR_MSK_CHN0            (0x3C)
#define AUDIF_IIS_RX_OVERRUN_CHN0         (0x40)
#define AUDIF_IIS_TX_OVERRUN_CHN0         (0x44)
#define AUDIF_IIS_RX_FIFO_CFG_CHN0        (0x48)
#define AUDIF_IIS_TX_FIFO_CFG_CHN0        (0x4C)
#define AUDIF_IIS_RX_FIFO_FULSH_CHN0      (0x50)
#define AUDIF_IIS_TX_FIFO_FLUSH_CHN0      (0x54)

#define AUDIF_IIS_LEFT_RX_CHN1_FIFO       (0x60)
#define AUDIF_IIS_LEFT_TX_CHN1_FIFO       (0x60)
#define AUDIF_IIS_RIGHT_RX_CHN1_FIFO      (0x64)
#define AUDIF_IIS_RIGHT_TX_CHN1_FIFO      (0x64)
#define AUDIF_IIS_RX_ENABLE_CHN1          (0x68)
#define AUDIF_IIS_TX_ENABLE_CHN1          (0x6C)
#define AUDIF_IIS_RX_CFG_CHN1             (0x70)
#define AUDIF_IIS_TX_CFG_CHN1             (0x74)
#define AUDIF_IIS_INT_STA_CHN1            (0x78)
#define AUDIF_IIS_ISR_MSK_CHN1            (0x7C)
#define AUDIF_IIS_RX_OVERRUN_CHN1         (0x80)
#define AUDIF_IIS_TX_OVERRUN_CHN1         (0x84)
#define AUDIF_IIS_RX_FIFO_CFG_CHN1        (0x88)
#define AUDIF_IIS_TX_FIFO_CFG_CHN1        (0x8C)
#define AUDIF_IIS_RX_FIFO_FULSH_CHN1      (0x90)
#define AUDIF_IIS_TX_FIFO_FLUSH_CHN1      (0x94)

#define AUDIF_IIS_LEFT_RX_CHN2_FIFO       (0xA0)
#define AUDIF_IIS_LEFT_TX_CHN2_FIFO       (0xA0)
#define AUDIF_IIS_RIGHT_RX_CHN2_FIFO      (0xA4)
#define AUDIF_IIS_RIGHT_TX_CHN2_FIFO      (0xA4)
#define AUDIF_IIS_RX_ENABLE_CHN2          (0xA8)
#define AUDIF_IIS_TX_ENABLE_CHN2          (0xAC)
#define AUDIF_IIS_RX_CFG_CHN2             (0xB0)
#define AUDIF_IIS_TX_CFG_CHN2             (0xB4)
#define AUDIF_IIS_INT_STA_CHN2            (0xB8)
#define AUDIF_IIS_ISR_MSK_CHN2            (0xBC)
#define AUDIF_IIS_RX_OVERRUN_CHN2         (0xC0)
#define AUDIF_IIS_TX_OVERRUN_CHN2         (0xC4)
#define AUDIF_IIS_RX_FIFO_CFG_CHN2        (0xC8)
#define AUDIF_IIS_TX_FIFO_CFG_CHN2        (0xCC)
#define AUDIF_IIS_RX_FIFO_FULSH_CHN2      (0xD0)
#define AUDIF_IIS_TX_FIFO_FLUSH_CHN2      (0xD4)

#define AUDIF_IIS_LEFT_RX_CHN3_FIFO       (0xE0)
#define AUDIF_IIS_LEFT_TX_CHN3_FIFO       (0xE0)
#define AUDIF_IIS_RIGHT_RX_CHN3_FIFO      (0xE4)
#define AUDIF_IIS_RIGHT_TX_CHN3_FIFO      (0xE4)
#define AUDIF_IIS_RX_ENABLE_CHN3          (0xE8)
#define AUDIF_IIS_TX_ENABLE_CHN3          (0xEC)
#define AUDIF_IIS_RX_CFG_CHN3             (0xF0)
#define AUDIF_IIS_TX_CFG_CHN3             (0xF4)
#define AUDIF_IIS_INT_STA_CHN3            (0xF8)
#define AUDIF_IIS_ISR_MSK_CHN3            (0xFC)
#define AUDIF_IIS_RX_OVERRUN_CHN3         (0x100)
#define AUDIF_IIS_TX_OVERRUN_CHN3         (0x104)
#define AUDIF_IIS_RX_FIFO_CFG_CHN3        (0x108)
#define AUDIF_IIS_TX_FIFO_CFG_CHN3        (0x10C)
#define AUDIF_IIS_RX_FIFO_FULSH_CHN3      (0x110)
#define AUDIF_IIS_TX_FIFO_FLUSH_CHN3      (0x114)

#define AUDIF_IIS_RX_FIFO                 (0x1C0)
#define AUDIF_IIS_RX_FIFO_RST             (0x1C4)
#define AUDIF_IIS_TX_FIFO                 (0x1C8)
#define AUDIF_IIS_TX_FIFO_RST             (0x1CC)
#define AUDIF_IIS_COMP_PARAM2             (0x1F0)
#define AUDIF_IIS_COMP_PARAM1             (0x1F4)
#define AUDIF_IIS_COMP_VERSION            (0x1F8)    //0x3131322a
#define AUDIF_IIS_COMP_TYPE               (0x1FC)    //0x445701a0
#define AUDIF_IIS_DMA_CONTORL             (0x200)

#define AUDIF_IIS_RX_SLOT0_BUFF           (0x224)
#define AUDIF_IIS_TX_SLOT0_BUFF           (0x224)
#define AUDIF_IIS_RX_SLOT1_BUFF           (0x228)
#define AUDIF_IIS_TX_SLOT1_BUFF           (0x228)
#define AUDIF_IIS_RX_SLOT2_BUFF           (0x22C)
#define AUDIF_IIS_TX_SLOT2_BUFF           (0x22C)
#define AUDIF_IIS_RX_SLOT3_BUFF           (0x230)
#define AUDIF_IIS_TX_SLOT3_BUFF           (0x230)
#define AUDIF_IIS_RX_SLOT4_BUFF           (0x234)
#define AUDIF_IIS_TX_SLOT4_BUFF           (0x234)
#define AUDIF_IIS_RX_SLOT5_BUFF           (0x238)
#define AUDIF_IIS_TX_SLOT5_BUFF           (0x238)
#define AUDIF_IIS_RX_SLOT6_BUFF           (0x23C)
#define AUDIF_IIS_TX_SLOT6_BUFF           (0x23C)
#define AUDIF_IIS_RX_SLOT7_BUFF           (0x240)
#define AUDIF_IIS_TX_SLOT7_BUFF           (0x240)
#define AUDIF_IIS_TDM_CFG                 (0x2AC)    //diff F1
#define AUDIF_IIS_RX_SLOT_EN_0            (0x2B0)    //diff F1
#define AUDIF_IIS_RX_SLOT_EN_1            (0x2B4)    //diff F1
#define AUDIF_IIS_TX_SLOT_EN_0            (0x2C0)    //diff F1
#define AUDIF_IIS_TX_SLOT_EN_1            (0x2C4)    //diff F1
#define AUDIF_IIS_TX_SLOT_EN_2            (0x2C8)    //diff F1
#define AUDIF_IIS_TX_SLOT_EN_3            (0x2CC)    //diff F1
#define AUDIF_IIS_TX_EM_STATUS_0          (0x2D0)    //diff F1
#define AUDIF_IIS_TX_EM_STATUS_1          (0x2D4)    //diff F1
#define AUDIF_IIS_TX_EM_STATUS_2          (0x2D8)    //diff F1
#define AUDIF_IIS_TX_EM_STATUS_3          (0x2DC)    //diff F1

/*AUDIF_IIS_IIS_ENA 0x0*/
#define AUDIF_IIS_IEN                     (0)  //width:1
#define AUDIF_IIS_INTF_TYPE               (1)  //width:3    diff F1, 0:IIS standard 1:TMD 2:IIS left justified 3:IIS right justified
#define AUDIF_IIS_FRAME_OFF               (5)  //width:1
#define AUDIF_IIS_TDM_SLOTS               (8)  //width:5    diff F1, from 16slot to 32slot,4bit to 5bitwidth
#define AUDIF_IIS_MASTER_MODE_REG         (15) //width:1    0X0:SLAVE 0X1:MASTER
#define AUDIF_IIS_SD_ENDIAN               (16) //width:1    diff F1, new, 0:MSB 1:LSB

/*AUDIF_IIS_RX_ENA 0x4*/
#define AUDIF_IIS_RXEN                    (0)  //width:1

/*AUDIF_IIS_TX_ENA 0x8*/
#define AUDIF_IIS_TXEN                    (0)  //width:1

/*AUDIF_IIS_CLK_ENA 0xc*/
#define AUDIF_IIS_CLKEN                   (0)  //width:1

/*AUDIF_IIS_CLK_CFG 0x10*/
#define AUDIF_IIS_SCLKG                   (0)  //width:3    diff F1 0:4-> 0:5, 0:gating disable 1:gating after 12 sclk 2:16 3:20 4:24 5:32
#define AUDIF_IIS_WSS                     (3)  //width:3    diff F1,2bit to 3bit,0:16 1:24 2:32 3:64 4:128 5:256
#define AUDIF_TDM_SLOT_LENGTH             (8)  //width:3    diff F1,new, 0:12 1:16 2:20 3:24 4:32

/*AUDIF_IIS_RX_FIFO_RESET 0x14*/
#define AUDIF_IIS_RXFFR                   (0)  //width:1

/*AUDIF_IIS_TX_FIFO_RESET 0x18*/
#define AUDIF_IIS_TXFFR                   (0)  //width:1

/*AUDIF_IIS_STS 0x1C*/
#define AUDIF_IIS_TFE                     (0)  //width:1    tx fifo real empty status

/*AUDIF_IIS_RX_ENABLE_CHN0 0x28*/
#define AUDIF_IIS_RXCHEN0                 (0)  //width:1

/*AUDIF_IIS_TX_ENABLE_CHN0 0x2C*/
#define AUDIF_IIS_TXCHEN0                 (0)  //width:1

/*AUDIF_IIS_RX_CFG_CHN0 0x30*/
#define AUDIF_IIS_RX_WLEN                 (0)  //width:3

/*AUDIF_IIS_TX_CFG_CHN0 0x34*/
#define AUDIF_IIS_TX_WLEN                 (0)  //width:3

/*AUDIF_IIS_ISR_MSK_CHN0 0x3C*/
#define AUDIF_IIS_RX_AF_MASK              (0)  //width:1
#define AUDIF_IIS_RX_OVERRUN_MASK         (1)  //width:1
#define AUDIF_IIS_TX_AE_MASK              (4)  //width:1
#define AUDIF_IIS_TX_OVERRUN_MASK         (5)  //width:1
#define AUDIF_IIS_TX_UNDERRUN_MASK        (6)  //width:1

/*AUDIF_IIS_RX_FIFO_RST 0x1C4*/
#define AUDIF_IIS_RST_RX_FIFO             (0)  //width:1

/*AUDIF_IIS_TX_FIFO_RST 0x1CC*/
#define AUDIF_IIS_RST_TX_FIFO             (0)  //width:1

/*AUDIF_IIS_COMP_PARAM2 0x1F0*/
#define AUDIF_IIS_RX_WORDSIZE_0           (0)  //width: 3
#define AUDIF_IIS_RX_WORDSIZE_1           (3)  //width: 3
#define AUDIF_IIS_RX_WORDSIZE_2           (7)  //width: 3
#define AUDIF_IIS_RX_WORDSIZE_3           (10) //width: 3

/*AUDIF_IIS_COMP_PARAM1 0x1F4*/
#define AUDIF_IIS_DATA_WIDTH              (0)  //width: 2
#define AUDIF_IIS_FIFO_DEPTH_GLOBAL       (2)  //width: 2
#define AUDIF_IIS_MODE_EN                 (4)  //width: 1
#define AUDIF_IIS_TRANSMITTER_BLOCK       (5)  //width: 1
#define AUDIF_IIS_RECEIVE_BLOCK           (6)  //width: 1
#define AUDIF_IIS_RX_CHANNELS             (7)  //width: 2
#define AUDIF_IIS_TX_CHANNELS             (9)  //width: 2
#define AUDIF_IIS_TX_WORDSIZE_0           (16) //width: 3
#define AUDIF_IIS_TX_WORDSIZE_1           (19) //width: 3
#define AUDIF_IIS_TX_WORDSIZE_2           (22) //width: 3
#define AUDIF_IIS_TX_WORDSIZE_3           (25) //width: 3

/*DSP_IIS_DMA_CONTROL 0x200*/
#define AUDIF_IIS_RSVD_DMAEN_RXCH_0       (0)                         //width: 1
#define AUDIF_IIS_RSVD_DMAEN_RXCH_1       (1)                         //width: 1
#define AUDIF_IIS_RSVD_DMAEN_RXCH_2       (2)                         //width: 1
#define AUDIF_IIS_RSVD_DMAEN_RXCH_3       (3)                         //width: 1
#define AUDIF_IIS_RSVD_DMAEN_TXCH_0       (8)                         //width: 1
#define AUDIF_IIS_RSVD_DMAEN_TXCH_1       (9)                         //width: 1
#define AUDIF_IIS_RSVD_DMAEN_TXCH_2       (10)                        //width: 1
#define AUDIF_IIS_RSVD_DMAEN_TXCH_3       (11)                        //width: 1
#define AUDIF_IIS_DMAEN_RXBLOCK           (16)                        //width: 1
#define AUDIF_IIS_DMAEN_TXBLOCK           (17)                        //width: 1

/*AUDIF_IIS_TDM_CFG 0x2AC*/
#define AUDIF_IIS_TMD_FRAME_OFF           (0)                         //width: 5
#define AUDIF_IIS_TMD_FRAME_OFF_RX        (8)                         //width: 5
#define AUDIF_IIS_TMD_FRAME_OFF_SEL       (15)                        //width: 1

/*AUDIF_IIS_RX_SLOT_EN_0 0x2B0*/
#define AUDIF_IIS_RXSLOT0_EN_0            (0)                         //width: 1
#define AUDIF_IIS_RXSLOT1_EN_0            (1)                         //width: 1
#define AUDIF_IIS_RXSLOT2_EN_0            (2)                         //width: 1
#define AUDIF_IIS_RXSLOT3_EN_0            (3)                         //width: 1
#define AUDIF_IIS_RXSLOT4_EN_0            (4)                         //width: 1
#define AUDIF_IIS_RXSLOT5_EN_0            (5)                         //width: 1
#define AUDIF_IIS_RXSLOT6_EN_0            (6)                         //width: 1
#define AUDIF_IIS_RXSLOT7_EN_0            (7)                         //width: 1
#define AUDIF_IIS_RXSLOT8_EN_0            (8)                         //width: 1
#define AUDIF_IIS_RXSLOT9_EN_0            (9)                         //width: 1
#define AUDIF_IIS_RXSLOT10_EN_0           (10)                        //width: 1
#define AUDIF_IIS_RXSLOT11_EN_0           (11)                        //width: 1
#define AUDIF_IIS_RXSLOT12_EN_0           (12)                        //width: 1
#define AUDIF_IIS_RXSLOT13_EN_0           (13)                        //width: 1
#define AUDIF_IIS_RXSLOT14_EN_0           (14)                        //width: 1
#define AUDIF_IIS_RXSLOT15_EN_0           (15)                        //width: 1

/*AUDIF_IIS_RX_SLOT_EN_1 0x2B4*/
#define AUDIF_IIS_RXSLOT0_EN_1            (0)                         //width: 1
#define AUDIF_IIS_RXSLOT1_EN_1            (1)                         //width: 1
#define AUDIF_IIS_RXSLOT2_EN_1            (2)                         //width: 1
#define AUDIF_IIS_RXSLOT3_EN_1            (3)                         //width: 1
#define AUDIF_IIS_RXSLOT4_EN_1            (4)                         //width: 1
#define AUDIF_IIS_RXSLOT5_EN_1            (5)                         //width: 1
#define AUDIF_IIS_RXSLOT6_EN_1            (6)                         //width: 1
#define AUDIF_IIS_RXSLOT7_EN_1            (7)                         //width: 1
#define AUDIF_IIS_RXSLOT8_EN_1            (8)                         //width: 1
#define AUDIF_IIS_RXSLOT9_EN_1            (9)                         //width: 1
#define AUDIF_IIS_RXSLOT10_EN_1           (10)                        //width: 1
#define AUDIF_IIS_RXSLOT11_EN_1           (11)                        //width: 1
#define AUDIF_IIS_RXSLOT12_EN_1           (12)                        //width: 1
#define AUDIF_IIS_RXSLOT13_EN_1           (13)                        //width: 1
#define AUDIF_IIS_RXSLOT14_EN_1           (14)                        //width: 1
#define AUDIF_IIS_RXSLOT15_EN_1           (15)                        //width: 1

/*AUDIF_IIS_TX_SLOT_EN_0 0x2C0*/
#define AUDIF_IIS_TXSLOT0_EN_0            (0)                         //width: 1
#define AUDIF_IIS_TXSLOT1_EN_0            (1)                         //width: 1
#define AUDIF_IIS_TXSLOT2_EN_0            (2)                         //width: 1
#define AUDIF_IIS_TXSLOT3_EN_0            (3)                         //width: 1
#define AUDIF_IIS_TXSLOT4_EN_0            (4)                         //width: 1
#define AUDIF_IIS_TXSLOT5_EN_0            (5)                         //width: 1
#define AUDIF_IIS_TXSLOT6_EN_0            (6)                         //width: 1
#define AUDIF_IIS_TXSLOT7_EN_0            (7)                         //width: 1
#define AUDIF_IIS_TXSLOT8_EN_0            (8)                         //width: 1
#define AUDIF_IIS_TXSLOT9_EN_0            (9)                         //width: 1
#define AUDIF_IIS_TXSLOT10_EN_0           (10)                        //width: 1
#define AUDIF_IIS_TXSLOT11_EN_0           (11)                        //width: 1
#define AUDIF_IIS_TXSLOT12_EN_0           (12)                        //width: 1
#define AUDIF_IIS_TXSLOT13_EN_0           (13)                        //width: 1
#define AUDIF_IIS_TXSLOT14_EN_0           (14)                        //width: 1
#define AUDIF_IIS_TXSLOT15_EN_0           (15)                        //width: 1

/*AUDIF_IIS_TX_SLOT_EN_1 0x2C4*/
#define AUDIF_IIS_TXSLOT0_EN_1            (0)                         //width: 1
#define AUDIF_IIS_TXSLOT1_EN_1            (1)                         //width: 1
#define AUDIF_IIS_TXSLOT2_EN_1            (2)                         //width: 1
#define AUDIF_IIS_TXSLOT3_EN_1            (3)                         //width: 1
#define AUDIF_IIS_TXSLOT4_EN_1            (4)                         //width: 1
#define AUDIF_IIS_TXSLOT5_EN_1            (5)                         //width: 1
#define AUDIF_IIS_TXSLOT6_EN_1            (6)                         //width: 1
#define AUDIF_IIS_TXSLOT7_EN_1            (7)                         //width: 1
#define AUDIF_IIS_TXSLOT8_EN_1            (8)                         //width: 1
#define AUDIF_IIS_TXSLOT9_EN_1            (9)                         //width: 1
#define AUDIF_IIS_TXSLOT10_EN_1           (10)                        //width: 1
#define AUDIF_IIS_TXSLOT11_EN_1           (11)                        //width: 1
#define AUDIF_IIS_TXSLOT12_EN_1           (12)                        //width: 1
#define AUDIF_IIS_TXSLOT13_EN_1           (13)                        //width: 1
#define AUDIF_IIS_TXSLOT14_EN_1           (14)                        //width: 1
#define AUDIF_IIS_TXSLOT15_EN_1           (15)                        //width: 1

/*AUDIF_IIS_TX_SLOT_EN_2 0x2C0*/
#define AUDIF_IIS_TXSLOT0_EN_2            (0)                         //width: 1
#define AUDIF_IIS_TXSLOT1_EN_2            (1)                         //width: 1
#define AUDIF_IIS_TXSLOT2_EN_2            (2)                         //width: 1
#define AUDIF_IIS_TXSLOT3_EN_2            (3)                         //width: 1
#define AUDIF_IIS_TXSLOT4_EN_2            (4)                         //width: 1
#define AUDIF_IIS_TXSLOT5_EN_2            (5)                         //width: 1
#define AUDIF_IIS_TXSLOT6_EN_2            (6)                         //width: 1
#define AUDIF_IIS_TXSLOT7_EN_2            (7)                         //width: 1
#define AUDIF_IIS_TXSLOT8_EN_2            (8)                         //width: 1
#define AUDIF_IIS_TXSLOT9_EN_2            (9)                         //width: 1
#define AUDIF_IIS_TXSLOT10_EN_2           (10)                        //width: 1
#define AUDIF_IIS_TXSLOT11_EN_2           (11)                        //width: 1
#define AUDIF_IIS_TXSLOT12_EN_2           (12)                        //width: 1
#define AUDIF_IIS_TXSLOT13_EN_2           (13)                        //width: 1
#define AUDIF_IIS_TXSLOT14_EN_2           (14)                        //width: 1
#define AUDIF_IIS_TXSLOT15_EN_2           (15)                        //width: 1

/*AUDIF_IIS_TX_SLOT_EN_3 0x2C4*/
#define AUDIF_IIS_TXSLOT0_EN_3            (0)                         //width: 1
#define AUDIF_IIS_TXSLOT1_EN_3            (1)                         //width: 1
#define AUDIF_IIS_TXSLOT2_EN_3            (2)                         //width: 1
#define AUDIF_IIS_TXSLOT3_EN_3            (3)                         //width: 1
#define AUDIF_IIS_TXSLOT4_EN_3            (4)                         //width: 1
#define AUDIF_IIS_TXSLOT5_EN_3            (5)                         //width: 1
#define AUDIF_IIS_TXSLOT6_EN_3            (6)                         //width: 1
#define AUDIF_IIS_TXSLOT7_EN_3            (7)                         //width: 1
#define AUDIF_IIS_TXSLOT8_EN_3            (8)                         //width: 1
#define AUDIF_IIS_TXSLOT9_EN_3            (9)                         //width: 1
#define AUDIF_IIS_TXSLOT10_EN_3           (10)                        //width: 1
#define AUDIF_IIS_TXSLOT11_EN_3           (11)                        //width: 1
#define AUDIF_IIS_TXSLOT12_EN_3           (12)                        //width: 1
#define AUDIF_IIS_TXSLOT13_EN_3           (13)                        //width: 1
#define AUDIF_IIS_TXSLOT14_EN_3           (14)                        //width: 1
#define AUDIF_IIS_TXSLOT15_EN_3           (15)                        //width: 1

/****************************************************************************************************
 * AUDTOP Definitions
 ****************************************************************************************************/
#define AUDTOP_BASE_ADDR                  (ASP_AUD_D_PATH_CTRL_BASE_ADDR)

/* IIS0 register list*/
#define AUDTOP_MPDM0                      (AUDTOP_BASE_ADDR + 0x00)
#define AUDTOP_MPDM1                      (AUDTOP_BASE_ADDR + 0x04)
#define AUDTOP_MPDM2                      (AUDTOP_BASE_ADDR + 0x08)

/* AUDTOP_MPDM0 0x0 */
#define AUDTOP_REG_AUD_EN_0               (0)                       //width:1
#define AUDTOP_REG_LEFT_EN_0              (1)                       //width:1
#define AUDTOP_REG_RIGHT_EN_0             (2)                       //width:1
#define AUDTOP_REG_DEC_MODE_0             (3)                       //width:5
#define AUDTOP_REG_GAIN_0                 (8)                       //width:3
#define AUDTOP_REG_UX_SWAP_0              (11)                      //width:2

/* AUDTOP_MPDM1 0x4 */
#define AUDTOP_REG_AUD_EN_1               (0)                       //width:1
#define AUDTOP_REG_LEFT_EN_1              (1)                       //width:1
#define AUDTOP_REG_RIGHT_EN_1             (2)                       //width:1
#define AUDTOP_REG_DEC_MODE_1             (3)                       //width:5
#define AUDTOP_REG_GAIN_1                 (8)                       //width:3
#define AUDTOP_REG_UX_SWAP_1              (11)                      //width:2

/* AUDTOP_MPDM1 0x8 */
#define AUDTOP_REG_AUD_EN_2               (0)                       //width:1
#define AUDTOP_REG_LEFT_EN_2              (1)                       //width:1
#define AUDTOP_REG_RIGHT_EN_2             (2)                       //width:1
#define AUDTOP_REG_DEC_MODE_2             (3)                       //width:5
#define AUDTOP_REG_GAIN_2                 (8)                       //width:3
#define AUDTOP_REG_UX_SWAP_2              (11)                      //width:2

#endif
//_XR_AUDIF_REG_F3_H_
