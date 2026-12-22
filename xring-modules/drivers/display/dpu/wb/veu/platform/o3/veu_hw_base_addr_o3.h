/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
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

#ifndef _VEU_BASE_ADDR_O3_H_
#define _VEU_BASE_ADDR_O3_H_

#define VEU_TOP                             0x0
#define VEU_TOP_MEM_SD_EXIT_NUM             0x18
#define VEU_INT                             0xC000

#define VEU_FUNC_IRQ_RAW                    0x40
#define VEU_FUNC_IRQ_MASK                   0x48
#define VEU_FUNC_IRQ_STATUS                 0x4c
#define VEU_DBG_IRQ_MASK                    0x50

#define VEU_CTL_TOP                         0x4000
#define VEU_SCENE_CTL0                      0x4400
#define VEU_WB0_SEL_ID                      0x38

#define VEU_CMDLIST                         0x8000

#define RDMA_TOP                            0x100000
#define RDMA_TOP_DBG_INT                    0xf0
#define MMU_TOP                             0x103000

#define RDMA_PATH                           0x104000
#define RDMA_DBG_INT                        0x240
#define RDMA_PATH_DBG1                      0x26c
#define RDMA_PATH_DBG2                      0x270

#define WB_CORE                             0x104400

#define RDMA_TBU                            0x107000
#define WDMA_TBU                            0x107400

#define PIPE_TOP                            0x108000
#define VEU_DE_BASE                         0x108800
#define VEU_SCL_8X8_BASE                    0x109000
#define VEU_2DSCL_BASE                      0x10A000

#define VEU_RDMA_TOP_DMAC0_ID_TRANS         0x40
#define VEU_RDMA_TOP_ARB0_DBG_INFO          0x100
#define VEU_RDMA_TOP_ARB1_DBG_INFO          0x104
#define VEU_RDMA_TOP_ARB0_DBG_IRQ_RAW       0xfc
#define VEU_RDMA_TOP_RDMA_PATH_DBG_INFO     0x6c

#define VEU_RDMA_PATH_DBG_INFO              0x24c

#define VEU_CMDLIST_CH_ARCACHE              0xc0
#define VEU_CMDLIST_ERR_INT0                0x610
#define VEU_CMDLIST_ERR_INT1                0x620
#define VEU_CMDLIST_ERR_INT2                0x630
#define VEU_CMDLIST_CH_DBG                  0x650
#define VEU_CMDLIST_TOP_DBG                 0x670
#define VEU_CMDLIST_CUR_NOD_ADDRL_NML_DBG   0x680
#define VEU_CMDLIST_CUR_NOD_ADDRH_NML_DBG   0x6c0
#define VEU_CMDLIST_EVENT_NOGET_DBG         0x780

#define DPU_CTL_SW_CLR                      0x48
#define DPU_CTL_SW_CLR_ST                   0x26C

#define VEU_MMU_TOP_DMAC0_RD_OUTS_NUM       0x8
#endif /* _VEU_BASE_ADDR_O3_H_ */
