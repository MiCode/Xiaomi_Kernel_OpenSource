/* SPDX-License-Identifier: GPL-2.0 */
/*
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

#ifndef _DPU_MDR_H_
#define _DPU_MDR_H_

/**
 * dpu_noc_ub_init - Initialize NOC/UB bus error dump infrastructure.
 *
 * @dev: The device structure for the DPU device
 */
int dpu_noc_ub_init(struct device *dev);

/**
 * dpu_noc_ub_unregister - Unregister NOC/UB bus callbacks.
 */
void dpu_noc_ub_unregister(void);

#endif
