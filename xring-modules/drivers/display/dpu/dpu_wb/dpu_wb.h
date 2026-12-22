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

#ifndef _DPU_WB_H_
#define _DPU_WB_H_

#include <linux/hrtimer.h>
#include <drm/drm_device.h>
#include <drm/drm_writeback.h>
#include <display/xring_dpu_drm.h>
#include "dpu_hw_wb.h"
#include "dpu_hw_wb_scaler.h"
#include "display/xring_stripe_common.h"

enum dpu_hw_wb_id {
	WB_ID_0,
	WB_ID_1,
	WB_ID_MAX = WB_INVALID_ID,
};

/**
 * dpu_wb_connector - the dpu wb connector structure
 * @base: the drm writeback connector
 * @index: the index of dpu connector
 * @drm_dev: the drm device pointer
 * @hw_wb: the hardware handle pointer of writeback
 * @hw_wb_scaler: the hardware handle pointer of writeback 1d scaler
 */
struct dpu_wb_connector {
	struct drm_writeback_connector base;
	u32 index;
	bool mid_enable;

	struct drm_device *drm_dev;
	struct dpu_hw_wb *hw_wb;
	struct dpu_hw_wb_scaler *hw_wb_scaler;
};

#define to_dpu_wb_connector(x) \
		container_of(x, struct dpu_wb_connector, base)

/**
 * dpu_wb_connector_state - the dpu wb connector state structure
 * @base: the drm connector state
 */
struct dpu_wb_connector_state {
	struct drm_connector_state base;
};

#define to_dpu_wb_connector_state(x) \
		container_of(x, struct dpu_wb_connector_state, base)

/**
 * dpu_wb_resource_reserve - reserve hardware resource for wb
 * @connector: drm connector pointer
 * @pipe_id: the connected crtc index
 * @blk_id: the block id
 * @test_only: is only for testing
 *
 * Return: zero on success, -errno on failure
 */
int dpu_wb_resource_reserve(struct drm_connector *connector, u32 pipe_id,
		unsigned long blk_id, bool test_only);

/**
 * dpu_wb_resource_release - release the hardware resource for wb
 * @connector: drm connector pointer
 */
void dpu_wb_resource_release(struct drm_connector *connector);

/**
 * dpu_wb_commit - dpu wb commit
 * @state: the pointer for drm_atomic_state
 */
void dpu_wb_commit(struct drm_atomic_state *state);

void dpu_unmount_offline_scene_ctrl(struct drm_crtc_state *new_state);

#endif /* _DPU_WB_H_ */
