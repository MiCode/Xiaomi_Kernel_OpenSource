/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (c) 2026-2026 XRing Technologies Co., Ltd.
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

#ifndef _DPU_HW_NOC_UB_DUMP_H_
#define _DPU_HW_NOC_UB_DUMP_H_

#include "dpu_hw_common.h"

/**
 * dpu_hw_noc_errlog_dump - read NOC errlog registers, print, and clear
 *
 * Reads 8 Arteris NOC errlog registers, prints via DPU_WARN,
 * and clears by writing 0x1 to ERRCLR.
 * Must be called with spinlock held (IRQ context).
 */
void dpu_hw_noc_errlog_dump(void);

/**
 * dpu_hw_ub_errlog_dump - read UB errlog registers, print, and clear
 *
 * Iterates all 6 UB instances (2 PAXC + 4 AA), reads status,
 * if active reads detailed registers, prints via DPU_WARN, and clears.
 * Must be called with spinlock held (IRQ context).
 */
void dpu_hw_ub_errlog_dump(void);

#endif /* _DPU_HW_NOC_UB_DUMP_H_ */
