/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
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

#ifndef DPU_HW_ULPS_H
#define DPU_HW_ULPS_H

#include <linux/mutex.h>
#include <linux/types.h>

struct drm_connector;
struct drm_crtc_state;

struct hw_ulps_state {
	bool enable;
	u64 enter_num;
	u64 exit_num;
	u64 enter_frame_no;
	u64 exit_frame_no;
	u32 vote_count;
	struct mutex lock;
};

#if defined(CONFIG_XRING_DPU_DSI_ULPS)

/**
 * dpu_hw_ulps_init - init hw ulps state for a crtc
 *
 * @hw_ulps: pointer to hw_ulps_state embedded in dpu_crtc
 */
void dpu_hw_ulps_init(struct hw_ulps_state *hw_ulps);

/**
 * dpu_hw_ulps_enable_with_cmdlist - enable hw ulps with cmdlist
 *
 * @new_state: new crtc state
 */
void dpu_hw_ulps_enable_with_cmdlist(struct drm_crtc_state *new_state);

/**
 * dpu_hw_ulps_disable_with_cmdlist - disable hw ulps with cmdlist
 *
 * @new_state: new crtc state
 */
void dpu_hw_ulps_disable_with_cmdlist(struct drm_crtc_state *new_state);

/**
 * dpu_hw_ulps_disable - disable hw ulps with cpu
 *
 * @param: the dpu kms module param pointer
 */
void dpu_hw_ulps_disable(struct dpu_kms_module_param *param);

/**
 * dpu_hw_ulps_status_dump - dump hw ulps status
 *
 * @new_state: new crtc state
 */
void dpu_hw_ulps_status_dump(struct drm_crtc_state *new_state);

/**
 * dpu_hw_ulps_ctrl_dyn - dynamic ctrl hw ulps
 *
 * @connector: the drm connector pointer
 * @enable: true:enable, false:disable
 */
void dpu_hw_ulps_ctrl_dyn(struct drm_connector *connector, bool enable);

/**
 * dpu_hw_ulps_exception_recovery - recovery hw ulps status when exception happens
 *
 * @new_state: point of new crtc state
 * @connector: point of drm connector
 */
void dpu_hw_ulps_exception_recovery(struct drm_crtc_state *new_state,
		struct drm_connector *connector);

#else
static inline void dpu_hw_ulps_init(struct hw_ulps_state *hw_ulps) {}
static inline void dpu_hw_ulps_enable_with_cmdlist(struct drm_crtc_state *new_state) {}
static inline void dpu_hw_ulps_disable_with_cmdlist(struct drm_crtc_state *new_state) {}
static inline void dpu_hw_ulps_disable(struct dpu_kms_module_param *param) {}
static inline void dpu_hw_ulps_status_dump(struct drm_crtc_state *new_state) {}
static inline void dpu_hw_ulps_ctrl_dyn(struct drm_connector *connector, bool enable) {}
static inline void dpu_hw_ulps_exception_recovery(struct drm_crtc_state *new_state,
		struct drm_connector *connector) {}
#endif /* CONFIG_XRING_DPU_DSI_ULPS */
#endif
