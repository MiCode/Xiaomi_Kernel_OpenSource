/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023-2024 XiaoMi, Inc.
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

#ifndef _DPU_STRIPE_H_
#define _DPU_STRIPE_H_

#include "dpu_hw_common.h"
#include "color/xring_dpu_color.h"
#include "display/xring_stripe_common.h"
#include <drm/drm_connector.h>
#include <drm/drm_writeback.h>
#include <drm/drm_framebuffer.h>
#include "dpu_plane.h"
#include "dpu_color.h"
#include "dpu_wb.h"
#include "dpu_crtc.h"

void dpu_hw_plane_stripe_cmdlist_prepare(struct drm_plane *plane);
bool dpu_stripe_plane_cmdlist_append(struct drm_plane *plane, s64 frame_id);

int dpu_plane_create_stripe_properties(struct drm_plane *plane);
void dpu_stripe_commit(struct drm_atomic_state *state);

#endif /* _DPU_STRIPE_H_ */
