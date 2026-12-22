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

#ifndef _DP_CONNECTOR_H_
#define _DP_CONNECTOR_H_

#include <drm/drm_device.h>
#include <drm/drm_connector.h>
#include <drm/drm_encoder.h>
#include "dpu_drv.h"
#include "dp_display.h"

struct dp_connector;

/**
 * dp_stream_feature_ctrl - structure for controlling dp module
 * @dsc_enable: change the default dsc enabled state
 * @black_frame_enable: if transferring black when screen is off
 * @tmg_test_mode: tmg self test mode index, dp-dsc will be disabled if enable this option
 * @vg_test_mode: vg self test mode index, dp-dsc will be disabled if enable this option
 */
struct dp_stream_feature_ctrl {
	/* 0:disable 1:enable -1:unspecific */
	int dsc_enable;

	bool black_frame_enable;

	/* 0 means disable, test pattern starts from 1 */
	u32 tmg_test_mode;
	/* 0 means disable, test pattern starts from 1 */
	u32 vg_test_mode;
};

struct dp_stream_status {
	/* indicate the first screen-on frame after plug-in */
	bool first_on;
	/* indicate the last screen-off frame before plug-out */
	bool last_off;

	struct dp_display_timing *timing;
	bool is_dsc_enabled;
	bool is_audio_playing;
	/* if screen on/off frame is committed */
	bool is_connector_enabled;
	/* if tmg video is playing */
	bool is_tmg_stream_on;
	/* if dptx video is playing */
	bool is_dptx_stream_on;
	/* if stream is ready to enter low power mode */
	bool is_lp_rdy;
	/* if ipi clock is on */
	bool is_ipi_on;

	/* the max pixel clk that link supportted, in unit of kHz */
	u64 maxpclk_khz;
	/* the max pixel clk that link supportted when dsc enable, in unit of kHz */
	u64 dsc_maxpclk_khz;

	struct dp_tmg_debug_state tmg_debug_state;
};

struct dp_display_stream {
	/* parent pointer */
	struct dp_display *display;
	struct drm_connector *connector;

	/* display pipeline */
	u8 id;
	struct dp_panel *panel;
	struct clk *ipi_clk;
	bool dsc_supported;

	struct dp_stream_feature_ctrl feature_ctrl;
	struct dp_stream_status status;

	/* dptx interrupt ops */
	struct dp_intr_ops *intr_ops;

	/* task, worker and work for dp low-power function */
	struct task_struct *worker_task;
	struct kthread_worker worker;
	struct kthread_delayed_work lp_enter_work;

	struct mutex lock;
};

/**
 * @intr_init - dp interrupt init platform function
 * @intr_deinit - dp interrupt deinit platform function
 * @intr_register - dp interrupt register platform function
 * @intr_unregister - dp interrupt unregister platform function
 * @cfg_done_intr_id_get - dp cfg done intr id get platform function
 */
struct dp_conn_platform_ops {
	/* intr releated ops */
	int (*intr_init)(struct dp_connector *dp_conn);
	void (*intr_deinit)(struct dp_connector *dp_conn);
	int (*intr_register)(struct drm_connector *connector, u32 intr_type);
	void (*intr_unregister)(struct drm_connector *connector, u32 intr_type);
	u32 (*cfg_done_intr_id_get)(struct dp_connector *dp_conn);
};

struct dp_connector {
	struct dp_display *display;

	bool is_audio_connected;
	bool is_connected;
	bool is_used;

	int fixed_port_no;
	struct drm_dp_mst_port *port;

	struct dp_display_stream *stream;
	struct drm_connector base;
	struct drm_encoder *encoder;

	/* connector property used for interaction with HAL */
	struct drm_property *hdr_caps_property;
	struct drm_property_blob *hdr_caps_blob;
	struct drm_property *hdr_metadata_property;
	struct drm_property *stream_id_property;

	struct dp_conn_platform_ops *platform_ops;
};
#define to_dp_connector(x) container_of(x, struct dp_connector, base)

/**
 * dp_connector_state - the dp connector state structure
 * @base: the drm connector state
 * @metadata_update: if metadata is updated
 * @metadata: metadata pointer to record userspace buffer
 * @static_metadata: static metadata data
 * @dynamic_metadata: dynamic metadata data
 */
struct dp_connector_state {
	struct drm_connector_state base;

	bool metadata_update;

	struct dp_hdr_metadata metadata;
	struct dp_hdr_static_metadata static_metadata;
	struct dp_hdr_dynamic_metadata dynamic_metadata;
};

#define to_dp_connector_state(x) \
		container_of(x, struct dp_connector_state, base)

/**
 * dp_encoder - the dp encoder structure
 * @base: the drm encoder
 * @stream: the pointer of dp display stream
 */
struct dp_encoder {
	struct drm_encoder base;
	struct dp_display_stream *stream;
};

#define to_dp_encoder(x) container_of(x, struct dp_encoder, base)

/**
 * dp_drm_init - init dp drm
 * @pdev: the pointer of platform device
 *
 * Return: zero on success, -errno on failure
 */
int dp_drm_init(struct platform_device *pdev);

/**
 * dp_drm_deinit - deinit dp drm
 * @pdev: the pointer of platform device
 */
void dp_drm_deinit(struct platform_device *pdev);

/**
 * dp_connector_update_hdr_caps_property - update hdr caps blob property
 * @connector: the pointer of dp drm connector
 */
void dp_connector_update_hdr_caps_property(struct drm_connector *connector);

/*
 * dp_connector_pack_fmt_get - get post pipe pack data format
 * @connector: the pointer of dp drm connector
 */
enum pack_data_format dp_connector_pack_fmt_get(struct drm_connector *connector);

enum dpu_tmg_id dp_connector_get_mounted_tmg_id(struct drm_connector *connector);

u8 dp_connector_port_sel(struct drm_connector *connector);

bool is_lp_enable(struct dp_display_stream *stream);

bool is_black_frame_enable(struct dp_display_stream *stream);

/**
 * dp_display_tmg_state_get - get tmg state with dp display
 * @stream: the pointer of dp display stream
 *
 * read tmg underflow count and tmg state, save in display->status. if dp
 * encoder is disable, tmg hardware is inaccessible, tmg underflow count and
 * tmg state will remain unchanged.
 *
 * Return: zero on success or -errno on failure
 */
int dp_display_tmg_state_get(struct dp_display_stream *stream);

/**
 * dp_display_video_stream_self_test - enable self test or not for video stream
 * @stream: the pointer of dp display stream
 */
void dp_display_video_stream_self_test(struct dp_display_stream *stream);

void dp_display_ipi_clock_off(struct dp_display_stream *stream);

/**
 * dp_display_video_stream_on - enable dp video stream
 * @stream: the pointer of display stream
 */
void dp_display_video_stream_on(struct dp_display_stream *stream);

void dp_display_video_stream_off(struct dp_display_stream *stream);

void dp_display_dptx_video_stream_on(struct dp_display_stream *stream);

void dp_display_dptx_video_stream_off(struct dp_display_stream *stream);

/* only disable tmg video stream */
void dp_display_tmg_video_stream_off(struct dp_display_stream *stream);

void dp_encoder_disable_auto_cg(struct drm_encoder *encoder);

void dp_encoder_enable_auto_cg(struct drm_encoder *encoder);

/**
 * dp_display_check_prepare_video_config - prepare video information
 * @stream: the pointer of display stream
 * @mode: drm display mode
 *
 * prepare video information and dsc information for dp display
 */
int dp_display_check_prepare_video_config(struct dp_display_stream *stream,
		struct drm_display_mode *mode);

int dp_display_stream_init(struct dp_display *display, u8 id);

void dp_display_stream_deinit(struct dp_display *display, u8 id);

#endif
