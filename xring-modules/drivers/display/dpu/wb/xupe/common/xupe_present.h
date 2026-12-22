/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (C) 2026 XiaoMi, Inc.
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
#ifndef _XUPE_PRESENT_H_
#define _XUPE_PRESENT_H_
#include "display/xring_wb.h"
#include "xupe_wb_core.h"

struct xupe_data;
struct frame_info;
int xupe_present(struct xupe_data *xupe_data, struct frame_info *frame_info);

#endif
