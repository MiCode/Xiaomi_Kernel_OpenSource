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

#ifndef _DPU_PLANE_H_
#define _DPU_PLANE_H_

#include <linux/mutex.h>
#include <drm/drm_atomic.h>
#include <drm/drm_plane.h>
#include <display/xring_dpu_drm.h>
#include "dpu_hw_rch.h"
#include "dpu_pre_color.h"
#include "display/xring_stripe_common.h"
#include "dpu_res_mgr.h"

/**
 * dpu_plane - the structure of dpu plane
 * @base: the drm plane
 * @hw_rch: the hardware handle of rch
 * @hw_rch_top: the hardware handle of rch_top
 * @mutex: the mutex lock for plane
 * @acquire_fence_fd_prop: the drm property pointer of acquire fence fd
 * @sharefd_prop: sharefd propperty pointer for each plane dmabuf
 * @ext_state_prop: packed plane scalar props (see dpu_plane_ext_state)
 * @prepq_ext_state_prop: packed prepq EN props (see dpu_plane_prepq_ext_state)
 * @cmdlist_node_prop: cmdlist node propperty pointer for user cmdlist
 * @stripe_para_blob_prop: pointer of wb stripe para blob property
 * @stripe_para_blob_size: plane stripe blob size property
 * @plane_slice_node_id: the array for saveing node id in stripe cmdlist config scence
 * @color: the plane color(prepq) pointer
 * @pre_rch_id: init rch id with first frame
 * @pre_zpos: init zpos with first frame
 */
struct dpu_plane {
	struct drm_plane base;
	struct dpu_hw_rch *hw_rch;
	struct dpu_hw_rch *hw_rch_bind;
	struct dpu_hw_rch_top *hw_rch_top;
	struct dpu_hw_rch_top *hw_rch_top_bind;
	struct mutex mutex;

	struct drm_property *source_split_para_prop;
	struct drm_property *acquire_fence_fd_prop;
	struct drm_property *sharefd_prop;
	struct drm_property *cmdlist_node_prop;
	struct drm_property *ext_state_prop;
	struct drm_property *prepq_ext_state_prop;

	struct drm_property *stripe_para_blob_prop;
	u32 stripe_para_blob_size;

	s64 plane_slice_node_id[MAX_STRIPE_COUNT];

	struct plane_color *color;

	u8 pre_rch_id;
	u8 pre_zpos;
	bool hw_rch_reserve_skipped; /* prepare_fb skipped hw_rch reserve */
};

#define to_dpu_plane(x) container_of(x, struct dpu_plane, base)

/**
 * dpu_plane_state - the state structure of dpu plane
 * @base: the drm plane
 * @rch_id: the id of rch
 * @extender_mode: the layer extender mode, left_right or up_down mode
 * @sram_info: the rch sram param, sw, base_addr, left, right and total size
 * @color_state: the plane color state
 * @fence: the acquire fence pointer
 * @is_protected_buffer: the plane is protected buffer or not
 * @plane_stripe_count: the count of stripes in this plane
 * @plane_valid_stripe_count: the count of valid stripes in this plane
 * @stripe_para_blob_id: plane stripe para blob id
 * @is_usr_node: cmdlist node from user
 * @rch_node_id: cmdlist node id for plane rdma
 * @color_node_id: cmdlist node id for plane pq
 * @slice_cnt: WFD sink slice count
 */
struct dpu_plane_state {
	struct drm_plane_state base;
	u32 rch_id;
	u8 extender_mode;

	struct dpu_sram_info sram_info;
	struct plane_color_state color_state;
	struct dma_fence *fence;

	s64 sharefd;

	u8 is_protected_buffer;
	u16 plane_stripe_count;
	u16 plane_valid_stripe_count;
	u64 stripe_para_blob_id;

	bool is_usr_node;
	s64 rch_node_id;
	s64 color_node_id;

	u8 slice_cnt;

	enum layer_side_type layer_side;

	struct dpu_source_split_param source_split_param;
	bool is_source_split_layer;
};

#define to_dpu_plane_state(x) \
	container_of(x, struct dpu_plane_state, base)

/**
 * dpu_plane_init - init the dpu plane
 * @drm_dev: the pointer of drm device
 * @possible_crtcs: possible crtcs for plane
 * @plane_type: the type of plane
 *
 * Return: valid pointer on success, invalid pointer on failure
 */
struct drm_plane *dpu_plane_init(struct drm_device *drm_dev,
		u32 possible_crtcs, enum drm_plane_type plane_type);

#endif /* _DPU_PLANE_H_ */
