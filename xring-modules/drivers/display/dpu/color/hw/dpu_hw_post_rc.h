/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2025-2015 XiaoMi, Inc.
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

#include "dpu_hw_parser.h"
#include "dpu_hw_common.h"
#include "dpu_hw_color.h"

struct color_postpq;
void postpq_rc_create_property(
		struct drm_crtc *crtc, struct color_postpq *postpq);

void postpq_rc_commit(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg);

void postpq_rc_enable(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg);
#endif /* _DPU_HW_POST_RC_H_ */
