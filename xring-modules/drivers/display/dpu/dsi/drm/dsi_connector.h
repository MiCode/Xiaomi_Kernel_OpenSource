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

#ifndef _DSI_CONNECTOR_H_
#define _DSI_CONNECTOR_H_

#include <drm/drm_connector.h>
#include <drm/drm_encoder.h>
#include <drm/drm_device.h>

#include "dsi_display.h"
#include "dpu_hw_ulps.h"

/**
 * dsi_connector_features - dsi connector features
 */
enum dsi_connector_features {
	/* Append new dsi connector features before DSI_CONNECTOR_FEATURE_MAX */
	DSI_CONNECTOR_FEATURE_ROI,
	DSI_CONNECTOR_FEATURE_MAX
};

/**
 * dsi_connector_state - the status of dsi connector
 * @base: the drm connector state
 * @roi_cfg: the dsi roi config
 * @power_mode: power mode property setting from user space
 * @pm_changed: power mode value change
 * @node_id: cmdlist node id for dsi
 */
struct dsi_connector_state {
	struct drm_connector_state base;
	struct drm_clip_rect roi_cfg;
	bool need_at_once;

	u32 power_mode;
	bool pm_changed;

	s64 node_id;
	s64 ulps_exit_node_id;
	s64 ulps_enter_node_id;

	s64 fs_pkt_node_id;
	s64 fe_pkt_node_id;
};

#define to_dsi_connector_state(x) \
	container_of((x), struct dsi_connector_state, base)

/**
 * dsi_connector - the structure of dsi connector
 * @base: the drm connector
 * @status: the connector status
 * @current_power_mode: current power mode setting
 * @new_power_mode: new power mode setting
 * @dsi_pm_mode_backup: save dsi power mode at pm suspend and restore at pm resume
 * @conn_lock: the dsi connector lock
 * @display: the dsi display phandle
 * @encoder: the drm encoder phandle
 * @drm_dev: the drm device phandle
 * @cmdlist_cfg_done_flag: the flag for cmdlist config done
 * @cmdlist_cfg_done_wq: the wait queue for cmdlist config done
 * @pu_align_size_prop: the dsi partial update align size property
 * @roi_prop: the dsi roi property
 * @blob_caps: the dsi blob caps property
 * @hdr_prop: the dsi hdr property
 * @hdr_blob: the dsi hdr blob property
 * @panel_caps_prop: the panel caps property
 * @panel_caps_blob: the panel caps blob property
 * @power_mode_prop: the dsi power mode property
 * @at_once_prop: the dsi at once property
 * @sw_clr_fail_cnt: counter for continous sw clr fail
 * @continous_succ_cnt: counter for continous present success
 * @power_count: power count of dsi connector
 * @lock: the cmdlist cmd send lock
 * @has_cmdlist_cmd: has cmdlist cmd in this frame
 * @hw_ulps: per-connector hw ulps state
 */
struct dsi_connector {
	struct drm_connector base;
	enum drm_connector_status status;

	u32 current_power_mode;
	u32 new_power_mode;
	u32 dsi_pm_mode_backup;
	struct mutex conn_lock;

	struct dsi_display *display;
	struct drm_encoder *encoder;
	struct drm_device *drm_dev;

	atomic_t cmdlist_cfg_done_flag;
	wait_queue_head_t cmdlist_cfg_done_wq;

	struct drm_property *sel_mixer_id_prop;
	struct drm_property *pu_align_size_prop;
	struct drm_property *roi_prop;
	struct drm_property_blob *blob_caps;
	struct drm_property *hdr_prop;
	struct drm_property_blob *hdr_blob;
	struct drm_property *panel_caps_prop;
	struct drm_property_blob *panel_caps_blob;
	struct drm_property *power_mode_prop;
	struct drm_property *at_once_prop;

	int sw_clr_fail_cnt;
	int continous_succ_cnt;
	u32 power_count;

	bool has_cmdlist_cmd;
	struct dsi_cmd_lock_handle *lock;

	struct hw_ulps_state hw_ulps;
};

#define to_dsi_connector(x) container_of(x, struct dsi_connector, base)

inline void dsi_connector_lock(struct dsi_connector *dsi_conn);

inline void dsi_connector_unlock(struct dsi_connector *dsi_conn);

#define for_each_dsi_connector(drm_conn, drm_dev, max_dsi_cnt, i) \
	for (i = 0; i < max_dsi_cnt && (drm_conn = dsi_connector_get_for_type(drm_dev, i)) && \
			drm_conn != NULL; i++)

/**
 * dsi_connector_ulps_enter - enter the ulps mode
 * @connector: drm connector phandle
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_connector_ulps_enter(struct drm_connector *connector);

/**
 * dsi_connector_ulps_exit - exit the ulps mode
 * @connector: drm connector phandle
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_connector_ulps_exit(struct drm_connector *connector);

/**
 * dsi_connector_create - create the dsi connector object
 * @drm_dev: the pointer of drm device
 * @drm_encoder: the connector corresponding encoder
 * @display: the dsi display
 *
 * Return: valid pointer on success, invalid pointer on failure
 */
struct drm_connector *dsi_connector_create(struct drm_device *drm_dev,
		struct drm_encoder *drm_encoder, struct dsi_display *display);

/**
 * dsi_connector_destroy - destroy the dsi connector instance and release
 * reserved resources.
 * @drm_connector: the drm connector phandle
 */
void dsi_connector_destroy(struct drm_connector *drm_connector);

/**
 * dsi_connector_is_cmd_mode - is dsi in cmd mode
 * @connector: the phandle of drm connector
 *
 * Return: true if the dsi is cmd mode or false otherwise.
 */
bool dsi_connector_is_cmd_mode(struct drm_connector *connector);

/**
 * dsi_primary_connector_get - get primary connector
 * @drm_dev: the phandle of drm device
 *
 * Return: valid pointer on success, error or null pointer on failure
 */
struct drm_connector *dsi_primary_connector_get(struct drm_device *drm_dev);

/**
 * dsi_connector_get_for_type - get dsi connector from drm dev and dsi display type
 * @drm_dev: the phandle of drm device
 * @drm_dev: dsi display type
 *
 * Return: valid pointer on success, error or null pointer on failure
 */
struct drm_connector *dsi_connector_get_for_type(struct drm_device *drm_dev, uint32_t type);

/**
 * dsi_connector_get_from_crtc_state - get dsi connector from drm_crtc_state
 * usually, a crtc will only find one connector
 * @new_state: the phandle of drm_crtc_state
 *
 * Return: valid pointer on success, error or null pointer on failure
 */
struct drm_connector *dsi_connector_get_from_crtc_state(struct drm_crtc_state *new_state);

/**
 * dsi_connector_pu_area_update - update the pu area
 * @connector: the pointer of drm connector
 * @state: the pointer of drm connector state
 *
 * Return: zero on success, -errno on failure
 */
int dsi_connector_pu_area_update(struct dsi_connector *connector,
		struct drm_atomic_state *state);

/**
 * dsi_connector_ctrl_mode_init - dsi controller enable
 *
 * @connector: the pointer of drm connector
 * Return: void
 */
void dsi_connector_ctrl_mode_init(struct drm_connector *connector);

u32 dsi_conn_cfg_done_intr_id_get(struct dsi_connector *dsi_conn);

void dsi_connector_platform_ops_init(struct dsi_connector *dsi_conn);

void dsi_connector_finish(struct dpu_kms_module_param *param);

void dsi_cont_display_res_force_release(struct drm_device *drm_dev);

void dsi_cmdlist_cfg_rdy_clr_handler(struct dsi_connector *dsi_conn);

void dsi_connector_at_once_update(struct dpu_kms_module_param *param);

#endif
