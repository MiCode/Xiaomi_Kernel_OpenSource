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

#ifndef _DPU_CMDLIST_COMMON_H_
#define _DPU_CMDLIST_COMMON_H_

#include "dpu_cmdlist_platform.h"
#include "dpu_cmdlist_hw_info.h"

#define MAX_CHANNEL_NODE 128

enum cmdlist_top_subsys {
	CMDLIST_TOP_DPU = 0,
	CMDLIST_TOP_VEU = 1,
	CMDLIST_TOP_MAX,
};

/**
 * dpu_cmdlist_init - init one cmdlist base
 * @hw_base: dpu or veu base addr
 * @channel_count: cmdlist hw channel count
 * @cmdlist_offset: cmdlist top offset
 * @ctl_top_offset: ctl top offset
 * @type: cmdlist top enum
 */
int dpu_cmdlist_init(void *hw_base, int channel_count, uint32_t cmdlist_offset, uint32_t ctl_top_offset,
		enum cmdlist_top_subsys type);

/**
 * dpu_cmdlist_deinit - deinit one cmdlist base
 */
void dpu_cmdlist_deinit(enum cmdlist_top_subsys type);

/**
 * release_cmdlist_by_type - release all cmdlist frames and non-persistent nodes for a given subsystem type (DPU/VEU)
 * @type: cmdlist base type
 * @label: label for logging
 * Return: number of nodes freed
 */
int release_cmdlist_by_type(enum cmdlist_top_subsys type,
		const char *label);

#endif
