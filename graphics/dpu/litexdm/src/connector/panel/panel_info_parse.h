// SPDX-License-Identifier: GPL-2.0-only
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

#ifndef _PANEL_INFO_PARSE_H_
#define _PANEL_INFO_PARSE_H_
#include "panel_mgr.h"

int parse_power_seq_info(void *fdt, int32_t offset,
		struct panel_seq_ctrl *seq_ctrl, const char *seq_name);
#endif