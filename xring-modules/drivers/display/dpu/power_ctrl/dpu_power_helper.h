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

#ifndef _DPU_POWER_HELPER_H_
#define _DPU_POWER_HELPER_H_

#include <drm/drm_atomic.h>

#include "dpu_power_mgr.h"

struct dpu_kms_module_param;

/**
 * dpu_power_request_type - the dpu power request type
 * PRESENT_POWER_REQUEST - power request from commit flow
 * IDLE_POWER_REQUEST - power request from idle flow
 */
enum dpu_power_request_type {
	PRESENT_POWER_REQUEST,
	IDLE_POWER_REQUEST,
};

/**
 * dpu_power_prepare_for_connector - do runtime power on at dpu drm commit tail
 * @power_mgr: the dpu power mgr pointer
 * @power_state: the dpu power state pointer
 * @new_state: the new crtc state
 * @old_state: the old crtc state
 */
void dpu_power_prepare_for_connector(struct dpu_power_mgr *power_mgr,
		struct dpu_power_state *power_state,
		struct drm_crtc_state *old_state,
		struct drm_crtc_state *new_state);

/**
 * dpu_power_prepare_for_crtc_common - do runtime power on at dpu drm commit tail
 * @power_ctrl: the dpu power ctrl pointer
 * @crtc: the crtc to do power prepare
 * @old_state: the old crtc state
 * @new_state: the new crtc state
 * @mask: the dpu partition power mask
 */
void dpu_power_prepare_for_crtc_common(struct dpu_power_ctrl *power_ctrl,
		struct drm_crtc *crtc,
		struct drm_crtc_state *old_state,
		struct drm_crtc_state *new_state,
		u32 mask);

/**
 * dpu_power_finish_for_crtc_common - do runtime power off at dpu drm commit tail
 * @power_ctrl: the dpu power ctrl pointer
 * @crtc: the crtc to do power finish
 * @old_state: the old crtc state
 * @new_state: the new crtc state
 * @mask: the dpu partition power mask
 */
void dpu_power_finish_for_crtc_common(struct dpu_power_ctrl *power_ctrl,
		struct drm_crtc *crtc,
		struct drm_crtc_state *old_state,
		struct drm_crtc_state *new_state,
		u32 mask);

/**
 * dpu_power_finish_for_connector - do runtime power off at dpu drm commit tail
 * @power_mgr: the dpu power mgr pointer
 * @power_state: the dpu power state pointer
 * @old_state: the old crtc state
 */
void dpu_power_finish_for_connector(
		struct dpu_power_mgr *power_mgr,
		struct dpu_power_state *power_state,
		struct drm_crtc_state *old_state,
		struct drm_crtc_state *new_state);

/**
 * dpu_power_prepare - do runtime power on at dpu drm commit tail
 * @param: the dpu kms module param pointer
 *
 * For each crtc, if old state doesn't need one partition's power, but new state
 * need it, then do power get on this partition.
 *
 * Note that this function just do power get, and must be called before touch
 * dpu hardware.
 */
void dpu_power_prepare(struct dpu_kms_module_param *param);

/**
 * dpu_power_finish - do runtime power off at dpu drm commit tail
 * @param: the dpu kms module param pointer
 *
 * For each crtc, if new state doesn't need one partition's power, but old state
 * need it, then do power put on this partition.
 */
void dpu_power_finish(struct dpu_kms_module_param *param);

/**
 * dpu_power_enable_for_crtc - enable crtc's power
 * @crtc: the crtc to do power enable
 * @mask: the dpu partition power mask
 * @type: the dpu power request type
 */
void dpu_power_enable_for_crtc(struct drm_crtc *crtc, u32 mask,
		enum dpu_power_request_type type);

/**
 * dpu_power_check - do power check before drm commit
 * @state: pointer of the current atomic state
 */
int dpu_power_check(struct drm_atomic_state *state);

/**
 * dpu_power_disable_for_crtc - disable crtc's power
 * @crtc: the crtc to do power disable
 * @mask: the dpu partition power mask
 * @type: the dpu power request type
 */
void dpu_power_disable_for_crtc(struct drm_crtc *crtc, u32 mask,
		enum dpu_power_request_type type);

/**
 * get_crtc_desired_power_mask - get crtc's desired power mask
 * @dpu_kms: the dpu kms pointer
 * @crtc: the drm crtc pointer
 *
 * Return: the crtc's desired power mask
 */
u32 get_crtc_desired_power_mask(struct dpu_kms *dpu_kms, struct drm_crtc *crtc);

/**
 * dpu_power_exception_recovery - do dpu power exception recover for frame power ctrl sence
 * @pipeline: the virt pipeline pointer
 */
void dpu_power_exception_recovery(struct dpu_virt_pipeline *pipeline);

/**
 * dpu_power_frame_ctrl_need_hw_restore - need do restore regs or not
 * @power_ctrl: the dpu power ctrl pointer
 *
 * Return: true for need restore, false for not
 */
bool dpu_power_frame_ctrl_need_hw_restore(struct dpu_power_ctrl *power_ctrl);

/**
 * get_power_ctrl_inst - Get the power ctrl inst object
 *
 * @crtc: the drm crtc pointer
 *
 * Return struct dpu_power_ctrl*
 */
struct dpu_power_ctrl *get_power_ctrl_inst(struct drm_crtc *crtc);

/**
 * dpu_power_ctrl_init - init per display power ctrl struct
 * @power_ctrl: the pointer of each display
 */
void dpu_power_ctrl_init(struct dpu_power_ctrl *power_ctrl);

/**
 * dpu_power_ctrl_deinit - deinit per display power ctrl struct
 * @power_ctrl: the pointer of each display
 */
void dpu_power_ctrl_deinit(struct dpu_power_ctrl *power_ctrl);
bool is_crtc_powered_on(struct dpu_kms *dpu_kms, struct drm_crtc *crtc);
#endif /* _DPU_POWER_HELPER_H_ */
