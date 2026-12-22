/*
 * SPDX_license-Identifier: GPL-2.0  WITH Linux-syscall-note OR BSD-3-Clause
 * Copyright (c) 2015, Verisilicon Inc. - All Rights Reserved
 *
 *
 *
 *
 * the terms of the GNU General Public License as published by the Free Software
 *
 * FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License along with
 *
 *
 *
 *
 *
 *
 *
 *
 *
 */

#ifndef __VCX_CFG_H__
#define __VCX_CFG_H__

#define RESOURCE_SHARED_INTER_SUBSYS        0
#define VCE_REGISTER_SIZE (ENCODER_REGISTER_SIZE)

#define HW_ASIC_ID_0               (0x90004000)
#ifdef EMU
#define SUBSYS_0_IO_ADDR               (0x6020000)
#else
#define SUBSYS_0_IO_ADDR               (0x600000)
#endif
#define SUBSYS_0_IO_SIZE               (10000*4)
#define SUBSYS0_VCMD_OFFSET            (0x0000)
#define SUBSYS0_VCE_OFFSET             (0x1000)
#define SUBSYS0_UFBC_OFFSET            (0x1C00)
#define SUBSYS0_MMU_OFFSET             (0xFFFF)
#define SUBSYS0_MMU_1_OFFSET           (0xFFFF)
#define SUBSYS0_L2CACHE_OFFSET         (0xFFFF)
#define SUBSYS0_DEC400_OFFSET          (0xFFFF)
#define SUBSYS0_AXIFE_OFFSET           (0x2000)
#define SUBSYS0_AXIFE_1_OFFSET         (0x3000)
#define SUBSYS0_AXI2TO1_OFFSET         (0xFFFF)
#define INT_PIN_SUBSYS_0_VCMD          (-1)
#define INT_PIN_SUBSYS_0_VCE           (-1)
#define INT_PIN_SUBSYS_0_UFBC          (-1)
#define INT_PIN_SUBSYS_0_MMU_1         (-1)
#define INT_PIN_SUBSYS_0_MMU           (-1)
#define INT_PIN_SUBSYS_0_L2CACHE       (-1)
#define INT_PIN_SUBSYS_0_DEC400        (-1)
#define INT_PIN_SUBSYS_0_AXIFE_1       (-1)
#define INT_PIN_SUBSYS_0_AXIFE         (-1)
#define INT_PIN_SUBSYS_0_AXI2TO1       (-1)

#define VCMD0_IRQ                       (INT_PIN_SUBSYS_0_VCMD)

#ifdef PCIE_EN
#ifdef EMU
#define VCMD_BUF_POOL_OFFSET 0x5000000
#define PCI_VENDOR_ID_HANTRO           0x1d9b
#define PCI_DEVICE_ID_HANTRO           0xface

#define PCI_H2_BAR              2

#define PCI_DDR_BAR 4
#else
#define VCMD_BUF_POOL_OFFSET 0x1000000
#define PCI_VENDOR_ID_HANTRO 0x10ee
#define PCI_DEVICE_ID_HANTRO 0x8014

#define PCI_H2_BAR 4

#define PCI_DDR_BAR             0
#endif
#endif
#endif
