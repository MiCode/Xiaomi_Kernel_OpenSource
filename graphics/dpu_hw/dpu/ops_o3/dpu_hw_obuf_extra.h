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

#ifndef _DPU_HW_OBUF_EXTRA_H_
#define _DPU_HW_OBUF_EXTRA_H_

#define OBUF_MEMORY_SIZE 588
#define MAX_MEM_NUM 9

enum dpu_obuf_id {
	DSI_TMG_OBUF0 = 0,
	DSI_TMG_OBUF1,
	DP_TMG_OBUF2,
	DP_TMG_OBUF3,
	DP_TMG_OBUF4,
	DP_TMG_OBUF5,
	MAX_OBUF_NUM,
};

#endif /* _DPU_HW_OBUF_EXTRA_H_ */
