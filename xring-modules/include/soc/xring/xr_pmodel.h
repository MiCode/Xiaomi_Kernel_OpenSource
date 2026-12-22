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
#ifndef __XR_PMODEL_H__
#define __XR_PMODEL_H__

#include <linux/types.h>

int pmodel_read_pwr_sum(int ch, uint64_t *dpwr_sum, uint64_t *spwr_sum);
int pmodel_read_pwr_avg(int ch, uint64_t *dpwr, uint64_t *spwr, int period_ms);

int pmodel_read_ddr_frame(uint32_t *buff, int i_size, int *o_size);

#endif
