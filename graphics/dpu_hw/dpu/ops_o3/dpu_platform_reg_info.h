/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (c) 2025-2025 XRing Technologies Co., Ltd.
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

#ifndef _DPU_PLATFORM_REG_INFO_H_
#define _DPU_PLATFORM_REG_INFO_H_

#define MEDIA1_SYS_CTRL_BASE          0xD1D00000
#define MEDIA1_SYS_CTRL_SIZE          0x0000C000
#define DPU_BASE_ADDR                 0xD0000000
#define DPU_BASE_SIZE                 0x02000000

#define UB_AA_DISP0_PDS_WRAP_ADDR     0x00040000
#define UB_AA_DISP1_PDS_WRAP_ADDR     0x00044000
#define UB_PAXC_DISP_0_WRAP_ADDR      0x00048000
#define UB_PAXC_DISP_1_WRAP_ADDR      0x0004c000
#define DISP_CUB_CTRL_ADDR            0x0005c000

#define DPU_DSI_OFFSET_START          0x00100000
#define DPU_DSI_OFFSET_END            0x001FFFFF

#define DPU_SYS_TOP_ADDR              0x00000000
#define DPU_P1H0_TOP_ADDR             0x00580000
#define DPU_P1H1_TOP_ADDR             0x00C28000
#define DPU_P2_TOP_ADDR               0x00700000
#define DPU_P3_TOP_ADDR               0x00B40000

#define DPU_P0_MMU_TOP_BASE           0x00083000
#define DPU_P1H0_MMU_TOP_BASE         0x00403000
#define DPU_P1H1_MMU_TOP_BASE         0x00C03000
#define DPU_P2_MMU_TOP_BASE           0x00603000

#define DPU_LP_CTRL_OFFSET            0x00010000

#define WDMA_DD_MMU_TBU_BASE          0x00c27000
#define DSC_RD_MMU_TBU_BASE           0x00087000

#define MEDIA1_CRG_ADDR               0xd1d84000
#define MEDIA1_CRG_SIZE               0x00004000
#define MEDIA1_CTRL_ADDR              0xd1e00000
#define MEDIA1_CTRL_SIZE              0x00004000

#define DPU_DVFS_ADDR                 0xd1d80000
#define DPU_DVFS_SIZE                 0x00004000

#define PERI_CRG_ADDR                 0xde850000
#define PERI_CRG_SIZE                 0x00004000
#define PCTRL_ADDR                    0xde840000
#define PCTRL_SIZE                    0x0000c000
#define LPIS_ACTRL_ADDR               0xcf200000
#define LPIS_ACTRL_SIZE               0x00004000
#define HSS1_CRG_ADDR                 0xcc004000
#define HSS1_CRG_SIZE                 0x00004000

#define MEDIA1_SYS_CTRL_DPU_RDMA0_SID 0x4000
#define DPU_DFX_TC_SRAM_DEPTH         8192
#define DPU_DFX_TC_BASE               0x14000

#define VEU_BASE_ADDR                 0xD1000000
#define VEU_BASE_SIZE                 0x0010C000
#define VEU_MMU_TOP_OFFSET            0x00103000
#define VEU_INT_OFFSET                0x0000C000
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK 0x48
#define VEU_INT_SMMU_TBU_RAS_INT_BIT  0x7

#define MEDIA1_SYS_CTRL_DPU_BYPASS_SID 0x4044
#define MEDIA1_SYS_CTRL_VEU_RDMA_SID   0x4048
#define MEDIA1_SYS_CTRL_VEU_WB_SID     0x404c

#define M1_DPU_BYPASS_0                0x00000910
#define M1_DPU_BYPASS_1                0x00000914
#define CLK_GT3_SET                    0x00000850

#define DPU_OBUF_OFFSET                0x00088000

#endif /* _DPU_PLATFORM_REG_INFO_H_ */
