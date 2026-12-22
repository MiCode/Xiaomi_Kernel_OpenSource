/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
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

#ifndef _DPU_PLANE_SEC_H_
#define _DPU_PLANE_SEC_H_

#include "dpu_hw_common.h"
#include "dpu_plane.h"
#include "dpu_hw_rch.h"

/**
 * dpu_sec_drm_rdma_cfg - compute per-frame DRM protection status
 * @plane: drm plane pointer
 * @channel_param: rch channel param to store protect_status
 */
void dpu_sec_drm_rdma_cfg(struct drm_plane *plane,
		struct rch_channel_param *channel_param);

/**
 * dpu_sec_layer_protect_status - execute SID configuration if status changed
 * @hw: hardware block pointer
 * @channel_param: rch channel param containing protect_status
 */
void dpu_sec_layer_protect_status(struct dpu_hw_blk *hw,
		struct rch_channel_param *channel_param);

#endif /* _DPU_PLANE_SEC_H_ */
