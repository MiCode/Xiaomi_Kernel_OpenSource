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

#ifndef _DPU_HW_RDMA_OPS_EXTRA_H_
#define _DPU_HW_RDMA_OPS_EXTRA_H_

#include "dpu_hw_common.h"

struct rch_channel_param {
	uint32_t sram_part_size;

	/* use for rdma dfx reg*/
	bool is_afbc;
	bool is_rot;
	bool drm_enable;
	uint32_t delay_frame_num;
	uint8_t protect_status;
};
#endif
