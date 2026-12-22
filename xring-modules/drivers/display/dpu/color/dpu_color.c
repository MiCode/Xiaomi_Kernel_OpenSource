// SPDX-License-Identifier: GPL-2.0-only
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

#include "dpu_color.h"
#include "dpu_log.h"
#include "dpu_crtc.h"
#include "dpu_kms.h"

int dpu_color_init(struct dpu_color **color, struct drm_device *dev)
{
	return dpu_prepq_blob_init(color, dev);
}

void dpu_color_deinit(struct dpu_color *color)
{
	dpu_prepq_blob_deinit(color);
}

int dpu_color_pq_event_init(struct drm_crtc *crtc, void *event)
{
	struct dpu_crtc_event *color_event = event;
	int ret;

	if (!crtc || !color_event)
		return -EINVAL;

	switch (color_event->event_type) {
	case DRM_PRIVATE_EVENT_POST_HISTOGRAM:
	case DRM_PRIVATE_EVENT_POST_LPUS:
	case DRM_PRIVATE_EVENT_POST_LPUS_V1:
	case DRM_PRIVATE_EVENT_POST_LM_HISTOGRAM:
	case DRM_PRIVATE_EVENT_POST_GCE_HISTOGRAM:
	case DRM_PRIVATE_EVENT_POST_GCE_HISTOGRAM_V1:
	case DRM_PRIVATE_EVENT_POST_INSPECT:
	case DRM_PRIVATE_EVENT_DEBURNIN_TIMEOUT:
		ret = dpu_color_postpq_event_init(crtc, event);
		break;
	case DRM_PRIVATE_EVENT_VCHN0_HISTOGRAM:
	case DRM_PRIVATE_EVENT_VCHN1_HISTOGRAM:
	case DRM_PRIVATE_EVENT_VCHN2_HISTOGRAM:
	case DRM_PRIVATE_EVENT_VCHN3_HISTOGRAM:
	case DRM_PRIVATE_EVENT_PRE_LTM:
		ret = dpu_color_prepq_event_init(crtc, event);
		break;
	default:
		DPU_DEBUG("unsupported color event type 0x%x\n", color_event->event_type);
		return -ENOENT;
	}
	return ret;
}
