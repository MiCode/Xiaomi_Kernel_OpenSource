/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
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

#ifndef _DPU_COLOR_H_
#define _DPU_COLOR_H_

#include "dpu_pre_color_platform.h"
#include <drm/drm_crtc.h>

/**
 * dpu_color - the global private dpu color instance
 * @dev: pointer to drm device
 * @pre_color: the prepq instance
 */
struct dpu_color {
	struct drm_device *dev;
	struct dpu_pre_color pre_color;
};

/**
 * dpu_color_init - create the global dpu color
 */
int dpu_color_init(struct dpu_color **color, struct drm_device *dev);

/**
 * dpu_color_deinit - destroy the global dpu color
 */
void dpu_color_deinit(struct dpu_color *color);

/**
 * dpu_color_pq_event_init - init event by hal
 */
int dpu_color_pq_event_init(struct drm_crtc *crtc, void *event);

#endif /* _DPU_PRE_COLOR_H_ */
