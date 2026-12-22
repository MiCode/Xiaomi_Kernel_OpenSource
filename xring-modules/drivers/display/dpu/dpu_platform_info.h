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

#ifndef _DPU_PLATFORM_INFO_H_
#define _DPU_PLATFORM_INFO_H_

#include "dpu_kms.h"

/**
 * is_dpu_platform_id_o3 - is current platform is o3 or not
 */
bool is_dpu_platform_id_o3(void);

/**
 * dpu_hw_platform_info_get - get hw platform info
 *
 * Return: 0 on success, others on failure
 */
int dpu_hw_platform_info_get(struct dpu_kms *dpu_kms);

/**
 * get_dpu_default_frame_timeout_ms - get default frame timeout value,
 *    used for check hw cfg done
 *
 * Return: timeout value(ms)
 */
u32 get_dpu_default_frame_timeout_ms(void);

/**
 * get_dpu_wait_acquire_fence_timeout_ms - get wait acquire fence timeout value,
 *    used for wait acquire fence
 *
 * Return: timeout value(ms)
 */
u32 get_dpu_wait_acquire_fence_timeout_ms(void);

/**
 * dpu_sw_clr_timeout_us_get - get sw cle timeout in us
 *
 * Return: timeout value(ms)
 */
u32 dpu_sw_clr_timeout_us_get(void);

#endif
