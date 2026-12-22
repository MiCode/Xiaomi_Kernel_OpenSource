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

#ifndef _DPU_CMDLIST_LOG_H_
#define _DPU_CMDLIST_LOG_H_

#include "dpu_cmdlist_platform.h"

#ifdef __KERNEL__
#include "dpu_log.h"
#else
#include <stdio.h>

#define DPU_ERROR(fmt, ...) printf("%s: " fmt "\n", __func__, ##__VA_ARGS__)
#define DPU_WARN(fmt, ...) printf("%s: " fmt "\n", __func__, ##__VA_ARGS__)
#define DPU_INFO(fmt, ...) printf("%s: " fmt "\n", __func__, ##__VA_ARGS__)
#define DPU_DEBUG(fmt, ...) printf("%s: " fmt "\n", __func__, ##__VA_ARGS__)

#define DPU_CMDLIST_DEBUG(fmt, ...) printf("%s: " fmt "\n", __func__, ##__VA_ARGS__)
#define DPU_CMDLIST_INFO(fmt, ...) printf("%s: " fmt "\n", __func__, ##__VA_ARGS__)
#define DPU_CMDLIST_ERROR(fmt, ...) printf("%s: " fmt "\n", __func__, ##__VA_ARGS__)

#define DPU_REG_DEBUG(fmt, ...) printf("%s: " fmt "\n", __func__, ##__VA_ARGS__)

#endif

#endif
