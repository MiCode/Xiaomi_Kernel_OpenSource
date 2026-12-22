/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (c) 2025-2015 XRing Technologies Co., Ltd.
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
/* Copyright (c) 2015-2018, The Linux Foundation. All rights reserved. */

#ifndef _DPU_HW_POST_RC_H_
#define _DPU_HW_POST_RC_H_

#include "osal.h"
#include "dpu_hw_common.h"
#include "dpu_hw_cap.h"
#include "dpu_color_internal.h"

struct color_postpq;
void postpq_rc_commit(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg);

void postpq_rc_enable(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg);
#endif /* _DPU_HW_POST_RC_H_ */
