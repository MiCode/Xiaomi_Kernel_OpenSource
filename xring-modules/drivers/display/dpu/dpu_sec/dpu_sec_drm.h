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

#ifndef _DPU_SEC_DRM_H_
#define _DPU_SEC_DRM_H_

#include "dpu_hw_common.h"
#include "dpu_plane.h"
#include "dpu_wb.h"

void dpu_sec_drm_wb_cfg(struct dpu_wb_connector *dpu_wb_conn,
		uint8_t wb_protected_en, uint8_t wb_blk_id);

/**
 * dpu_sec_is_primary_protect_drm_frame - Determine if the primary screen has protection plane
 * @crtc: point of primary crtc
 * @new_state: point of crtc state
 * @state: point of atomic state
 * Return: whether the current main screen crtc has protection plane switching
 */
enum protected_status dpu_sec_is_primary_protect_drm_frame(struct drm_crtc *crtc,
		struct drm_crtc_state *new_state, struct drm_atomic_state *state);

/**
 * dpu_sec_protect_drm_prepare - sec drm not enter idle on vidoe mode
 * @param: the dpu kms module param pointer
 */
void dpu_sec_protect_drm_prepare(struct dpu_kms_module_param *param);

#endif /* _DPU_SEC_DRM_H_ */
