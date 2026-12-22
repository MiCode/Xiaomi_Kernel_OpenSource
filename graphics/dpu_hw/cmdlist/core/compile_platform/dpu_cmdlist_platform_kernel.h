/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (c) 2023-2023 XRing Technologies Co., Ltd.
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

#ifndef __DPU_CMDLIST_PLATFORM_KERNEL_H__
#define __DPU_CMDLIST_PLATFORM_KERNEL_H__

#include "dksm_mem_pool.h"
#include "dpu_exception.h"

#define platform_zalloc(size) kzalloc(size, \
        (in_atomic() || in_interrupt()) ? GFP_ATOMIC : GFP_KERNEL)
#define platform_calloc(num, size) kcalloc(num, size, \
        (in_atomic() || in_interrupt()) ? GFP_ATOMIC : GFP_KERNEL)
#define platform_free(ptr) kfree(ptr)

#define platform_writel(val, addr) writel(val, addr)
#define platform_readl(addr) readl(addr)

#define cmdlist_buffer_alloc(size, pa) dksm_mem_pool_alloc(size, pa, DKSMBILL_CALLER_CMDLIST)
#define cmdlist_buffer_free(va, pa, size) dksm_mem_pool_free(va, pa, size, DKSMBILL_CALLER_CMDLIST)

#define cmdlist_dump_enabled() \
                ((g_dpu_msg_level >= DPU_LOG_LEVEL_DEBUG) && \
                (g_dpu_msg_category & DPU_CMDLIST))

#endif
