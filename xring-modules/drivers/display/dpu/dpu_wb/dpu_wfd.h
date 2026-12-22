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

#ifndef _DPU_WFD_H_
#define _DPU_WFD_H_

#include <display/xring_xplayer_uapi.h>
#include <drm/drm_writeback.h>
#include <drm/drm_framebuffer.h>
#include "dpu_plane.h"
#include "dpu_wb.h"

typedef void (*xplayer_notify_event_func)(enum xplayer_event);

/**
 * dpu_wfd_sink_cmdlist_append - append wfd sink video slice cmdlist nodes
 * @plane: drm_plane pointor
 * @frame_id: id of cmdlist frame
 */
bool dpu_wfd_sink_cmdlist_append(struct drm_plane *plane, s64 frame_id);

/**
 * dpu_wfd_sink_notify_vsync - notify vsync to wfd sink
 */
void dpu_wfd_notify_event(enum xplayer_event ev);

/**
 * dpu_wfd_sink_cmdlist_init - init wfd sink cmdlist
 */
void dpu_wfd_sink_cmdlist_init(void);

/**
 * dpu_wfd_sink_cmdlist_deinit - deinit wfd sink cmdlist
 */
void dpu_wfd_sink_cmdlist_deinit(void);

/**
 * dpu_wfd_sink_set_present_index - set wfd present index
 */
void dpu_wfd_sink_set_present_index(u8 slice_index);

void dpu_wfd_sink_set_sg_table(struct dma_buf *dmabuf, struct sg_table *sgt,
		int tlb_index, struct xplayer_iommu_format_info *iommu_info);
void dpu_wfd_sink_init(void);
void dpu_wfd_sink_deinit(void);
void dpu_wfd_sink_get_cmdlist_addr(dma_addr_t phy_addr[]);
void dpu_wfd_event_register(xplayer_notify_event_func func, bool is_source);
void dpu_wfd_event_unregister(bool is_source);
void dpu_wfd_sink_get_tlb_index(int *tlb_index);
void dpu_wfd_sink_get_cmdlist_config(uint32_t value[], int *tlb_index);

#endif
