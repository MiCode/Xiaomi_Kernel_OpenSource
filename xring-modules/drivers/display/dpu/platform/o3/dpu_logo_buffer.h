/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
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

#ifndef _DPU_LOGO_BUFFER_H_
#define _DPU_LOGO_BUFFER_H_

inline const char *dpu_logo_buffer_dts_path_get(void)
{
	return "/reserved-memory/rsv_mem_dpu_logo";
}

#endif
