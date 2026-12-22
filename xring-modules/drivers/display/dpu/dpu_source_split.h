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

#ifndef _DPU_SOURCE_SPLIT_H_
#define _DPU_SOURCE_SPLIT_H_

#include <linux/types.h>

struct dpu_kms;

bool is_source_split_enabled(void);

int dpu_source_split_init(struct dpu_kms *dpu_kms);

u32 get_bind_crtc_type(u32 crtc_type);

#endif /* _DPU_SOURCE_SPLIT_H_ */
