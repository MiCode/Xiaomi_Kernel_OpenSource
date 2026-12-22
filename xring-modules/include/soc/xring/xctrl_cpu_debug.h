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
#ifndef __XR_XCTRL_CPU_DEBUG_H__
#define __XR_XCTRL_CPU_DEBUG_H__
#include <soc/xring/vote_mng.h>
#include <dt-bindings/xring/platform-specific/xctrl_cpu_rpc/xctrlcpu_dbg_id.h>

int xctrl_cpu_debug_send(uint32_t *data, uint32_t size, uint32_t sync, uint32_t index);

#endif
