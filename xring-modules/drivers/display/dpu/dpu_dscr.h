/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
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

#ifndef _DPU_DSCR_H_
#define _DPU_DSCR_H_

#include <linux/types.h>

#include <display/xring_dpu_drm.h>
#include "dpu_crtc.h"
#include "dpu_hw_post_pipe_top_ops.h"

/**
 * struct dpu_dscr_cfg - the dpu dscr configure message
 * @is_dirty: dirty flag
 * @sel: dscr type select
 * @stride: actual size in bytes of one line in the buffer
 * @width: write-back width in bytes
 * @height: write-back height in lines
 * @base_addr_offset: write-back buffer base address offset
 * @sharefd: write-back buffer sharefd
 * @buf_addr_info: buffer iommu addr info, use only in kernel
 * @sbs_mode: panel is sbs mode or not, use only in kernel
 * @dsi_port: bit mask of dsi, use only in kernel
 * @use_cmdlist: use cmdlist to config dscr or not, use only in kernel
 * @slc_en: enable slc or not
 */
struct dpu_dscr_cfg {
	bool is_dirty;

	enum dpu_dscr_type sel;
	__u16 stride;
	__u16 width;
	__u16 height;
	__u64 base_addr_offset;
	__s64 sharefd;

	struct dpu_dscwr_buf_addr_info buf_addr_info;
	__u8 sbs_mode;
	__u8 dsi_port;

	__u8 use_cmdlist;
	__u8 slc_en;
};

/**
 * dpu_dscr_create_blob_properties - create blob properties for dpu dscr
 * @crtc: the pointer of drm crtc
 * @dpu_crtc: the pointer of dpu crtc
 *
 * Return: 0 on success, error number on failure
 */
int dpu_dscr_create_blob_properties(struct drm_crtc *crtc, struct dpu_crtc *dpu_crtc);

/**
 * dpu_dscr_buf_unlock_and_lock - unlock old and lock new the dscr buffer,
 *                                and save dma_buffer in dpu_crtc_state
 * @dpu_crtc_state: the pointer for drm_crtc_state
 * @lock_list: the pointer for list_head
 */
void dpu_dscr_buf_unlock_and_lock(struct dpu_crtc_state *dpu_crtc_state,
		struct list_head *lock_list);

/**
 * dpu_dscr_get_prop_cfg - get dpu dscr blob property configure message
 * @dscr_cfgs: array for dpu dscr configure message
 * @dpu_crtc_state: the pointer for dpu_crtc_state, contain dpu dscr blob property
 */
void dpu_dscr_get_prop_cfg(struct dpu_dscr_cfg *dscr_cfgs, struct dpu_crtc_state *dpu_crtc_state);

/**
 * dpu_dscr_commit - commit dpu dscr, configure dpu dscr hardware
 * @crtc: the pointer of drm crtc
 * @dscr_cfgs: array for dpu dscr config, each element is a hw dsc_rdma
 */
void dpu_dscr_commit(struct drm_crtc *crtc, struct dpu_dscr_cfg *dscr_cfgs);

#endif
