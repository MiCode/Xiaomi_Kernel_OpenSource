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

#ifndef _DPU_CMDLIST_PLATFORM_H_
#define _DPU_CMDLIST_PLATFORM_H_

#ifdef __KERNEL__
#include <compile_platform/dpu_cmdlist_platform_kernel.h>
#elif defined(__UEFI__)
#include <compile_platform/dpu_cmdlist_platform_uefi.h>
#else
#include <compile_platform/dpu_cmdlist_platform_win.h>
#endif

#endif
