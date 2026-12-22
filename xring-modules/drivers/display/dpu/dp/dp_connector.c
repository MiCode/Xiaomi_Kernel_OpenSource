// SPDX-License-Identifier: GPL-2.0-only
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

#include <linux/platform_device.h>
#include <linux/component.h>
#include <linux/version.h>
#include <drm/drm_atomic_helper.h>
#include <drm/drm_probe_helper.h>
#include <drm/display/drm_dp_helper.h>
#include <drm/drm_connector.h>
#include <drm/drm_atomic.h>
#include <drm/drm_vblank.h>
#include <drm/drm_property.h>
#include "dpu_flow_ctrl.h"
#include "dp_link.h"
#include "dpu_module_drv.h"
#include "dp_display.h"
#include "dp_connector.h"
#include "dp_aux.h"
#include "dpu_crtc.h"
#include "dpu_obuf.h"
#include "dp_mst.h"
#include "dpu_dsc_helper.h"
#include "dpu_intr_core.h"
#include "dpu_kms.h"

#define DP_LP_ENTER_DELAY_MS 10000
#define DP_MAX_MODE_WIDTH 3840

static struct drm_display_mode s_safe_mode = {
	DRM_MODE("640x480", DRM_MODE_TYPE_DRIVER | DRM_MODE_TYPE_PREFERRED,
	25175, 640, 656, 752, 800, 0, 480, 490, 492, 525, 0,
	DRM_MODE_FLAG_NHSYNC | DRM_MODE_FLAG_NVSYNC)
};

/* per stream operation */

bool is_lp_enable(struct dp_display_stream *stream)
{
	return stream->display->feature_ctrl.lp_enable;
}

bool is_black_frame_enable(struct dp_display_stream *stream)
{
	if (stream->status.is_dsc_enabled)
		return false;

	return stream->feature_ctrl.black_frame_enable;
}

int dp_display_tmg_state_get(struct dp_display_stream *stream)
{
	struct dp_hw_tmg *hw_tmg = stream->display->hw_modules.hw_tmg;

	/**
	 * if encoder is enable, update underflow_count and state to be the latest
	 * status, if encoder is disable, remain underflow_count and state unchanged
	 */
	if (stream->status.is_tmg_stream_on)
		hw_tmg->ops->get_state(hw_tmg, stream->id, &stream->status.tmg_debug_state);

	return 0;
}

static void dp_display_get_obuf_depth_info(struct dp_display_stream *stream,
		struct obuf_depth_info *depth_info)
{
	struct dp_display_timing *timing;

	if (!stream || !depth_info) {
		DP_ERROR("invalid parameter, display:%p, depth_info:%p\n",
				stream, depth_info);
		return;
	}

	timing = &stream->panel->video_info.timing;

	depth_info->width = timing->h_active;
	depth_info->vtotal = timing->v_total;
	depth_info->fps = timing->fps_thousand / 1000;
	depth_info->bpp = timing->color_depth;
	depth_info->obufen = dpu_obuf_get_obufen(DPU_OBUF_CLIENT_DP, stream->id + DP_TMG_OBUF2);
	depth_info->obuf_id = stream->id + DP_TMG_OBUF2;
}

static bool __check_dsc_enable(struct dp_display_stream *stream, struct drm_display_mode *mode)
{
	if (stream->feature_ctrl.dsc_enable == 0 ||
			!stream->dsc_supported ||
			!stream->panel->sink_caps.dsc_caps.dsc_supported)
		return false;

	/* force dsc to enable */
	if (stream->feature_ctrl.dsc_enable == 1)
		return stream->dsc_supported && stream->panel->sink_caps.dsc_caps.dsc_supported;

	/* default */
	return stream->dsc_supported &&
			stream->panel->sink_caps.dsc_caps.dsc_supported &&
			mode->clock > stream->status.maxpclk_khz &&
			!dp_panel_in_dsc_blacklist(stream->panel, mode);
}

static void dp_display_check_dsc_enable(struct dp_display_stream *stream,
		struct drm_display_mode *mode)
{
	struct dp_panel *panel = stream->panel;

	/* if vg or tmg self test is on, turn off dsc */
	if (stream->feature_ctrl.tmg_test_mode != 0 ||
			stream->feature_ctrl.vg_test_mode != 0) {
		panel->dsc_en = false;
		DP_STREAM_INFO("self test is on, turn off dsc automatically\n", stream->id);
		return;
	}

	panel->dsc_en = __check_dsc_enable(stream, mode);

	stream->status.is_dsc_enabled = panel->dsc_en;
}

static void dp_display_prepare_video_info(struct dp_display_stream *stream,
		struct drm_display_mode *mode)
{
	struct dp_panel_video_info *video_info = &stream->panel->video_info;

	/* convert to video_info.timing */
	stream->panel->funcs->set_timing(stream->panel, mode);

	stream->status.timing = &video_info->timing;
}

int dp_display_check_prepare_video_config(struct dp_display_stream *stream,
		struct drm_display_mode *mode)
{
	int ret = 0;

	DP_STREAM_DEBUG("display mode: %s\n", stream->id, mode->name);

	dp_display_check_dsc_enable(stream, mode);
	dp_display_prepare_video_info(stream, mode);

	ret = dp_panel_check_prepare_tmg_video_config(stream->panel);
	if (ret) {
		DP_ERROR("failed to prepare tmg video config\n");
		return ret;
	}

	ret = dp_panel_check_prepare_dptx_video_config(stream->panel);
	if (ret) {
		DP_STREAM_ERROR("failed to prepare dptx video config\n", stream->id);
		return ret;
	}

	return 0;
}

static void dp_display_clear_video_info(struct dp_display_stream *stream)
{
	stream->panel->funcs->clear_video_info(stream->panel);
}

void dp_display_ipi_clock_off(struct dp_display_stream *stream)
{
	if (!stream->status.is_ipi_on) {
		DP_STREAM_INFO("ipi clock is already off\n", stream->id);
		return;
	}

	clk_disable_unprepare(stream->ipi_clk);

	stream->status.is_ipi_on = false;
}

static int dp_display_ipi_clock_on(struct dp_display_stream *stream,
		struct dp_display_timing *timing, bool dsc_en)
{
	struct dp_hw_hss1 *hw_hss1 = stream->display->hw_modules.hw_hss1;
	u64 htotal, htotal_compressed;
	u64 base_rate, rate;
	u32 div_ratio;
	int ret;

	if (stream->status.is_ipi_on) {
		DP_STREAM_INFO("ipi clock is already on\n", stream->id);
		return 0;
	}

	htotal = timing->h_active + timing->h_blank;
	htotal_compressed = DIV_ROUND_UP(htotal, 6);

	base_rate = (u64)timing->pixel_clock_khz * 1000 * 1000;
	if (dsc_en)
		base_rate = base_rate / htotal * htotal_compressed;
	base_rate = base_rate / 4000;  /* ipi interface is 4 pixel mode */

	/* adjust rate and rate_div to suit ipi clock limitation */
	div_ratio = 1;
	rate = base_rate;
	while (rate < DP_IPI_CLOCK_HZ_MIN) {
		div_ratio += 1;
		rate += base_rate;
	}

	DP_STREAM_DEBUG("PLL rate: %llu, div_ratio: %u, ipi rate: %llu, pixel_clk:%llukhz\n",
			stream->id, rate, div_ratio, base_rate, base_rate / 250);
	if (rate > DP_IPI_CLOCK_HZ_MAX) {
		DP_ERROR("unsupported pixel clock rate (%llu)\n", rate);
		return -EINVAL;
	}

	hw_hss1->ops->ipi_clock_gate_off(hw_hss1->hw);

	ret = clk_set_rate(stream->ipi_clk, rate);
	if (ret) {
		DP_ERROR("failed to set ipi clock rate\n");
		return -EBUSY;
	}

	ret = clk_prepare_enable(stream->ipi_clk);
	if (ret) {
		DP_STREAM_ERROR("failed to enable ipi clock\n", stream->id);
		return -EBUSY;
	}

	hw_hss1->ops->ipi_clock_gate_on(hw_hss1->hw);

	hw_hss1->ops->set_ipi_clock_div_ratio(hw_hss1->hw, div_ratio);

	stream->status.is_ipi_on = true;

	return 0;
}

static void dp_display_line_buf_level_cfg(struct dp_display_stream *stream)
{
	struct dpu_flow_ctrl *flow_ctrl;
	struct obuf_depth_info depth_info;

	flow_ctrl = dpu_flow_ctrl_get(stream->display->drm_dev);
	dp_display_get_obuf_depth_info(stream, &depth_info);

	/* configure obuf level threshold */
	dpu_flow_line_buf_level_cfg(flow_ctrl, stream->display->hw_modules.hw_tmg->obuf_hw,
			FLOW_OBUF_LEVEL_DP, &depth_info);
}

void dp_display_video_stream_self_test(struct dp_display_stream *stream)
{
	struct dp_display *display = stream->display;
	struct dp_hw_sctrl *hw_sctrl = display->hw_modules.hw_sctrl;
	struct dp_hw_tmg *hw_tmg = display->hw_modules.hw_tmg;
	bool tmg_self_test_en = stream->feature_ctrl.tmg_test_mode != 0;
	bool vg_self_test_en = stream->feature_ctrl.vg_test_mode != 0;
	struct dp_hw_sctrl_vg_config vg_config = {
		.bpc = stream->panel->video_info.bpc,
		.timing = &stream->panel->video_info.timing,
		.test_index = stream->feature_ctrl.vg_test_mode,
	};

	hw_tmg->ops->enable_self_test(hw_tmg->hw[stream->id],
			stream->feature_ctrl.tmg_test_mode, tmg_self_test_en, false);

	/* configure vg self test */
	if (display->power->state == DP_POWER_STATE_ON)
		hw_sctrl->ops->enable_self_test(hw_sctrl->hw,
			stream->id, &vg_config, vg_self_test_en);

	if (tmg_self_test_en || vg_self_test_en)
		DP_STREAM_INFO("* DP self test is on *\n", stream->id);
}

static void dp_display_tmg_video_stream_on(struct dp_display_stream *stream)
{
	struct dp_hw_tmg *hw_tmg = stream->display->hw_modules.hw_tmg;
	struct dp_panel_video_info *video_info = &stream->panel->video_info;

	dpu_power_get_helper(BIT(DPU_PARTITION_0));

	/* set ipi clock frequency */
	if (dp_display_ipi_clock_on(stream, &video_info->timing, stream->panel->dsc_en)) {
		dpu_power_put_helper(BIT(DPU_PARTITION_0));
		DP_STREAM_ERROR("failed to set ipi clock\n", stream->id);
		return;
	}

	/* hardware restriction, tmg_en need to be configred first */
	hw_tmg->ops->enable(hw_tmg->hw[stream->id], true);

	/* configure flow ctrl */
	dp_display_line_buf_level_cfg(stream);

	/* configure tmg */
	hw_tmg->ops->obufen_config(hw_tmg, stream->id,
			dpu_obuf_get_obufen(DPU_OBUF_CLIENT_DP, stream->id + DP_TMG_OBUF2), true);
	hw_tmg->ops->config(hw_tmg->hw[stream->id], &stream->panel->tmg_config);

	stream->status.is_tmg_stream_on = true;
	DP_STREAM_INFO("* DP video stream is on *\n", stream->id);
}

void dp_display_dptx_video_stream_on(struct dp_display_stream *stream)
{
	struct dp_hw_ctrl *hw_ctrl = stream->display->hw_modules.hw_ctrl;
	struct dp_link *link = stream->display->link;
	struct dp_panel *panel = stream->panel;

	/* configure dptx video stream */
	panel->funcs->config_video(panel);
	hw_ctrl->ops->enable_video_transfer(hw_ctrl->hw, stream->id, true);
	link->funcs->dump_link_status(link);

	stream->status.is_dptx_stream_on = true;
}

void dp_display_video_stream_on(struct dp_display_stream *stream)
{
	dp_display_tmg_video_stream_on(stream);
	dp_display_dptx_video_stream_on(stream);
}

static void dp_display_send_black_frame(struct dp_display_stream *stream)
{
	struct dp_hw_tmg *hw_tmg = stream->display->hw_modules.hw_tmg;

	hw_tmg->ops->send_black_frame(hw_tmg->hw[stream->id]);

	DP_STREAM_INFO("* DP black frame is on *\n", stream->id);
}

void dp_display_tmg_video_stream_off(struct dp_display_stream *stream)
{
	struct dp_display *display = stream->display;
	struct dp_hw_tmg *hw_tmg = display->hw_modules.hw_tmg;
	bool obufen_updated;

	display->status.is_hdcp_encryption_enabled = false;

	dp_display_tmg_state_get(stream);

	hw_tmg->ops->enable(hw_tmg->hw[stream->id], false);

	/**
	 * if plug-out event is happened before, obufen_updated will be true here.
	 * otherwise, obufen_updated will be false here, and obuf will be released
	 * by following plug-out event.
	 */
	(void)dpu_obuf_check_obufen(DPU_OBUF_CLIENT_DP, &obufen_updated);
	dpu_obuf_update_obufen_cmt(DPU_OBUF_CLIENT_DP, obufen_updated);
	hw_tmg->ops->obufen_config(hw_tmg, stream->id, 0, false);

	dp_display_ipi_clock_off(stream);
	dpu_power_put_helper(BIT(DPU_PARTITION_0));

	stream->status.is_tmg_stream_on = false;
	DP_STREAM_INFO("* DP video stream is off *\n", stream->id);
}

void dp_display_dptx_video_stream_off(struct dp_display_stream *stream)
{
	struct dp_hw_ctrl *hw_ctrl = stream->display->hw_modules.hw_ctrl;

	hw_ctrl->ops->enable_video_transfer(hw_ctrl->hw, stream->id, false);

	stream->status.is_dptx_stream_on = false;
}

void dp_display_video_stream_off(struct dp_display_stream *stream)
{
	dp_display_tmg_video_stream_off(stream);
	dp_display_dptx_video_stream_off(stream);
}

static void dp_display_lp_enter_delayed_work_handle(struct kthread_work *work)
{
	struct kthread_delayed_work *delayed_work = container_of(work, struct kthread_delayed_work, work);
	struct dp_display_stream *stream = container_of(delayed_work, struct dp_display_stream, lp_enter_work);
	struct dp_display *display = stream->display;

	mutex_lock(&stream->lock);

	if (stream->status.is_connector_enabled) {
		DP_STREAM_INFO("dp video stream is already on\n", stream->id);
		goto fail;
	}

	/* if device is in charging state, skip */

	if (stream->status.is_audio_playing) {
		DP_STREAM_INFO("dp audio is playing\n", stream->id);
		goto fail;
	}

	if (stream->display->status.is_lp_enabled) {
		DP_STREAM_INFO("dp power is already in low power mode\n", stream->id);
		goto fail;
	}

	if (display->power->state == DP_POWER_STATE_OFF) {
		DP_STREAM_INFO("dp power is off\n", stream->id);
		goto fail;
	}

	if (display->status.hpd == DP_HPD_EVENT_PLUG_OUT) {
		DP_STREAM_INFO("dp hpd is plugged-out\n", stream->id);
		goto fail;
	}

	stream->status.is_lp_rdy = true;
	DP_STREAM_INFO("dp lp mode ready\n", stream->id);
	dp_display_try_lp_enter(display);

	mutex_unlock(&stream->lock);
	return;

fail:
	stream->status.is_lp_rdy = false;
	mutex_unlock(&stream->lock);
}

static int dp_display_work_init(struct dp_display_stream *stream)
{
	char worker_name[32];
	int ret;

	kthread_init_worker(&stream->worker);

	snprintf(worker_name, sizeof(worker_name), "dp_stream_worker_%d", stream->id);
	stream->worker_task = kthread_run(kthread_worker_fn,
			&stream->worker, worker_name);
	if (IS_ERR_OR_NULL(stream->worker_task)) {
		DP_STREAM_ERROR("failed to create dp stream lp thread\n", stream->id);
		ret = PTR_ERR(stream->worker_task);
		return ret;
	}

	kthread_init_delayed_work(&stream->lp_enter_work,
			dp_display_lp_enter_delayed_work_handle);

	return 0;
}

static void dp_display_work_deinit(struct dp_display_stream *stream)
{
	kthread_flush_worker(&stream->worker);
	kthread_stop(stream->worker_task);
}

static int dp_display_ipi_clk_get(struct platform_device *pdev, struct dp_display_stream *stream)
{
	const char *clock_name;
	int ret;

	ret = of_property_read_string_index(pdev->dev.of_node, "clock-names", stream->id, &clock_name);
	if (ret) {
		DP_ERROR("failed to parse power_name, index: %d\n", stream->id);
		return ret;
	}

	stream->ipi_clk = devm_clk_get(&pdev->dev, clock_name);
	if (IS_ERR(stream->ipi_clk)) {
		DP_ERROR("failed to get dp ipi clock\n");
		stream->ipi_clk = NULL;
		return -EINVAL;
	}

	return 0;
}

int dp_display_stream_init(struct dp_display *display, u8 id)
{
	struct dp_display_stream *stream;
	int ret;

	DP_STREAM_DEBUG("stream init\n", id);

	stream = kzalloc(sizeof(*stream), GFP_KERNEL);
	if (!stream) {
		DP_ERROR("failed to allocate memory for dp stream\n");
		return -ENOMEM;
	}

	stream->display = display;
	stream->id = id;
	stream->dsc_supported = display->parser->stream_dsc_support[id];
	stream->feature_ctrl.black_frame_enable = true;
	stream->feature_ctrl.dsc_enable = -1;

	ret = dp_panel_init(stream, &stream->panel);
	if (ret) {
		DP_ERROR("failed to init dp panel\n");
		goto err_panel;
	}

	ret = dp_display_ipi_clk_get(display->pdev, stream);
	if (ret) {
		DP_ERROR("failed to get ipi clk\n");
		goto err_ipi;
	}

	ret = dp_display_work_init(stream);
	if (ret) {
		DP_ERROR("failed to init dp work\n");
		goto err_work;
	}

	mutex_init(&stream->lock);

	display->streams[id] = stream;

	return 0;

err_work:
	stream->ipi_clk = NULL;
err_ipi:
	dp_panel_deinit(stream->panel);
err_panel:
	kfree(stream);

	return ret;
}

void dp_display_stream_deinit(struct dp_display *display, u8 id)
{
	struct dp_display_stream *stream;

	DP_STREAM_DEBUG("stream deinit\n", id);

	stream = display->streams[id];

	dp_display_work_deinit(stream);
	dp_panel_deinit(stream->panel);
	kfree(stream);
	display->streams[id] = NULL;
}

/* drm registerred funcs */

enum pack_data_format dp_connector_pack_fmt_get(struct drm_connector *connector)
{
	struct dp_connector *dp_conn;
	enum dp_bpc bpc;

	if (!connector) {
		DP_ERROR("parameter of connector is NULL\n");
		return POSTPIPE_PACK_FMT_RGB888;
	}

	dp_conn = to_dp_connector(connector);
	bpc = dp_conn->stream->panel->video_info.bpc;

	switch (bpc) {
	case DP_BPC_6:
		return POSTPIPE_PACK_FMT_RGB666;
	case DP_BPC_8:
		return POSTPIPE_PACK_FMT_RGB888;
	case DP_BPC_10:
		return POSTPIPE_PACK_FMT_RGB101010;
	default:
		return POSTPIPE_PACK_FMT_RGB888;
	}
}

u8 dp_connector_port_sel(struct drm_connector *connector)
{
	struct dp_connector *dp_conn = NULL;

	dp_conn = to_dp_connector(connector);
	if (!dp_conn) {
		DP_ERROR("invalid parameter of connector\n");
		return TMG2_DP0;
	}

	return TMG2_DP0 + dp_conn->stream->id;
}

enum dpu_tmg_id dp_connector_get_mounted_tmg_id(struct drm_connector *connector)
{
	return BIT(dp_connector_port_sel(connector));
}

void dp_connector_update_hdr_caps_property(struct drm_connector *connector)
{
	struct dp_connector *dp_conn = to_dp_connector(connector);
	struct dp_hdr_caps_sink *hdr_caps = &dp_conn->stream->panel->sink_caps.hdr_caps;

	if (hdr_caps->caps_valid)
		memcpy(dp_conn->hdr_caps_blob->data, (void *)hdr_caps,
				dp_conn->hdr_caps_blob->length);
	else
		memset(dp_conn->hdr_caps_blob->data, 0, dp_conn->hdr_caps_blob->length);
}

struct dp_blacklisted_timing {
	u16 hdisplay;
	u16 vdisplay;
	u16 htotal;
	u16 vtotal;
	u32 clock;
};

static const struct dp_blacklisted_timing dp_blacklisted_timings[] = {
	/* 4K CVT-RB2, causes screen corruption on some monitors, needs to be rejected*/
	{ 3840, 2160, 3920, 2222, 522610 },
};

static bool dp_connector_is_blacklisted_timing(const struct drm_display_mode *mode)
{
	int i;

	for (i = 0; i < ARRAY_SIZE(dp_blacklisted_timings); i++) {
		if (dp_blacklisted_timings[i].hdisplay == mode->hdisplay &&
		    dp_blacklisted_timings[i].vdisplay == mode->vdisplay &&
		    dp_blacklisted_timings[i].htotal == mode->htotal &&
		    dp_blacklisted_timings[i].vtotal == mode->vtotal &&
		    dp_blacklisted_timings[i].clock == mode->clock)
			return true;
	}

	return false;
}

static int dp_connector_get_modes(struct drm_connector *connector)
{
	struct drm_display_mode *mode;
	struct dp_connector *dp_conn;
	struct dp_display_stream *stream;
	struct drm_device *dev;
	const struct edid *edid;
	int ret;

	if (!connector) {
		DP_ERROR("invalid parameters, %pK\n", connector);
		return -EINVAL;
	}

	dev = connector->dev;
	dp_conn = to_dp_connector(connector);
	stream = dp_conn->stream;
	edid = stream->panel->edid;

	/* edid mode */
	if (edid) {
		struct edid *tmp_edid;

		ret = drm_connector_update_edid_property(connector, edid);
		if (ret) {
			DP_ERROR("failed to update EDID property, ret %d\n", ret);
			return -EINVAL;
		}

		tmp_edid = kmemdup(edid, edid_size(edid), GFP_KERNEL);
		if (!tmp_edid)
			return -ENOMEM;

		ret = drm_add_edid_modes(connector, tmp_edid);
		kfree(tmp_edid);

		return ret;
	}

	/* safe mode */
	mode = drm_mode_duplicate(dev, &s_safe_mode);
	if (mode)
		drm_mode_probed_add(connector, mode);

	return 1;
}

static int dp_connector_detect_ctx(struct drm_connector *connector,
		struct drm_modeset_acquire_ctx *ctx, bool force)
{
	struct dp_connector *dp_conn;
	struct dp_display *display;

	if (!connector || !ctx) {
		DP_ERROR("invalid parameters, %pK, %pK\n", connector, ctx);
		return -EINVAL;
	}

	dp_conn = to_dp_connector(connector);
	display = dp_conn->display;

	if (!display->status.is_training_done)
		return connector_status_disconnected;

	return dp_conn->is_connected ?
			connector_status_connected : connector_status_disconnected;
}

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
static enum drm_mode_status dp_connector_mode_valid(
		struct drm_connector *connector,
		struct drm_display_mode *mode)
#else
static enum drm_mode_status dp_connector_mode_valid(
		struct drm_connector *connector,
		const struct drm_display_mode *mode)
#endif
{
	struct dp_connector *dp_conn;
	struct dp_display_stream *stream;

	if (!connector || !mode) {
		DP_ERROR("invalid parameters, %pK, %pK\n", connector, mode);
		return MODE_ERROR;
	}

	dp_conn = to_dp_connector(connector);
	stream = dp_conn->stream;

	/* reject blacklisted non-standard timings */
	if (dp_connector_is_blacklisted_timing(mode)) {
		DP_INFO("reject blacklisted mode: %s %dx%d@%dHz clock=%dkHz\n",
				mode->name, mode->hdisplay, mode->vdisplay,
				drm_mode_vrefresh(mode), mode->clock);
		return MODE_ERROR;
	}

	/* hardware restriction */
	if (mode->clock > DP_MAX_IPI_CLK_KHZ || mode->hdisplay > DP_MAX_MODE_WIDTH)
		return MODE_ERROR;

	/**
	 * if mode->clock is under link bandwidth (with out dsc), report ok
	 * if mode->clock is exceed link bandwidth, but under dsc bandwidth and not in
	 * black list, return ok
	 */

	/* under the link bandwidth, ok */
	if (mode->clock < stream->status.maxpclk_khz)
		return MODE_OK;

	/* dsc will not enable when source or sink doesn`t support dsc, or force to disable */
	if (stream->feature_ctrl.dsc_enable == 0 ||
			!stream->dsc_supported ||
			!stream->panel->sink_caps.dsc_caps.dsc_supported)
		return MODE_ERROR;

	/* force dsc to enable */
	if (stream->feature_ctrl.dsc_enable == 1) {
		if (mode->clock < stream->status.dsc_maxpclk_khz)
			return MODE_OK;
	}

	/* default */
	/* support dsc, under the dsc link bandwidth and not in black list, ok */
	if (mode->clock < stream->status.dsc_maxpclk_khz &&
			!dp_panel_in_dsc_blacklist(stream->panel, mode))
		return MODE_OK;

	return MODE_ERROR;
}

static int dp_connector_atomic_check(struct drm_connector *connector,
		struct drm_atomic_state *state)
{
	struct dp_connector *dp_conn;
	struct dp_display *display;

	DP_DEBUG("dp connector atomic_check\n");

	if (!connector || !state) {
		DP_ERROR("invalid parameters, %pK, %pK\n", connector, state);
		return -EINVAL;
	}

	dp_conn = to_dp_connector(connector);
	display = dp_conn->display;

	if (!display->status.is_mst_enabled)
		return 0;

	return 0;
}

static void dp_connector_destroy(struct drm_connector *connector)
{
	struct dp_connector *dp_conn;

	if (!connector) {
		DP_ERROR("invalid parameters, %pK\n", connector);
		return;
	}

	dp_conn = to_dp_connector(connector);

	DP_INFO("[connector-%d]:%p %s destory\n",
			to_dp_connector(connector)->stream->id, connector, connector->name);

	drm_connector_unregister(connector);
	drm_connector_cleanup(connector);

	kfree(dp_conn);
}

static int dp_connector_fill_modes(struct drm_connector *connector,
		uint32_t max_width, uint32_t max_height)
{
	int mode_count;

	if (!connector) {
		DP_ERROR("invalid parameters, %pK\n", connector);
		return 0;
	}

	mode_count = drm_helper_probe_single_connector_modes(connector,
			max_width, max_height);

	return mode_count;
}

static struct drm_connector_state *dp_connector_atomic_duplicate_state(
		struct drm_connector *connector)
{
	struct dp_connector_state *dp_conn_state;

	if (!connector) {
		DP_ERROR("invalid parameters, %pK\n", connector);
		return NULL;
	}

	dp_conn_state = kzalloc(sizeof(*dp_conn_state), GFP_KERNEL);
	if (!dp_conn_state)
		return NULL;

	__drm_atomic_helper_connector_duplicate_state(connector,
			&dp_conn_state->base);

	return &dp_conn_state->base;
}

static void dp_connector_atomic_destroy_state(
		struct drm_connector *connector,
		struct drm_connector_state *state)
{
	struct dp_connector_state *dp_conn_state;

	if (!connector || !state) {
		DP_ERROR("invalid parameters, %pK, %pK\n",
				connector, state);
		return;
	}

	dp_conn_state = to_dp_connector_state(state);

	__drm_atomic_helper_connector_destroy_state(&dp_conn_state->base);

	kfree(dp_conn_state);
}

static void dp_connector_reset(struct drm_connector *connector)
{
	struct dp_connector *dp_conn;
	struct dp_connector_state *dp_conn_state;

	if (!connector) {
		DP_ERROR("invalid parameters, %pK\n", connector);
		return;
	}

	dp_conn = to_dp_connector(connector);

	if (connector->state) {
		dp_connector_atomic_destroy_state(connector, connector->state);
		connector->state = NULL;
	}

	dp_conn_state = kzalloc(sizeof(*dp_conn_state), GFP_KERNEL);
	if (!dp_conn_state)
		return;

	__drm_atomic_helper_connector_reset(connector, &dp_conn_state->base);
}

static int dp_connector_set_hdr_metadata(struct dp_connector_state *state,
		void __user *uptr)
{
	if (uptr == NULL) {
		DP_ERROR("invalid user pointer, %p\n", uptr);
		return -EINVAL;
	}

	if (copy_from_user(&state->metadata, uptr, sizeof(struct dp_hdr_metadata))) {
		DP_ERROR("failed to copy userspace hdr metadata\n");
		return -ENOMEM;
	}

	if (!state->metadata.buffer) {
		DP_ERROR("metadata buffer is NULL\n");
		return -EINVAL;
	}

	switch (state->metadata.type) {
	case DP_STATIC_METADATA:
		DP_DEBUG("parse static metadata");
		if (state->metadata.size != sizeof(struct dp_hdr_static_metadata)) {
			DP_ERROR("static metadata size is invalid: %d\n",
					state->metadata.size);
			return -EINVAL;
		}

		if (copy_from_user(&state->static_metadata,
				(void __user *)state->metadata.buffer, state->metadata.size)) {
			DP_ERROR("failed to copy userspace hdr static metadata\n");
			return -EINVAL;
		}
		state->metadata_update = true;
		break;
	case DP_DYNAMIC_METADATA_HDR10_PLUS:
		DP_DEBUG("parse dynamic metadata");
		if (state->metadata.size > DP_MAX_METADATA_SIZE - 4) {
			DP_ERROR("dynamic metadata size is beyond capabilities: %d\n",
					DP_MAX_METADATA_SIZE - 4);
			return -EINVAL;
		}

		state->dynamic_metadata.data[0] = 0x04;
		state->dynamic_metadata.data[1] = 0x00;
		state->dynamic_metadata.data[2] = state->metadata.size;
		state->dynamic_metadata.data[3] = 0x00;

		if (copy_from_user(&(state->dynamic_metadata.data[4]),
				(void __user *)state->metadata.buffer, state->metadata.size)) {
			DP_ERROR("failed to copy userspace hdr dynamic metadata\n");
			return -EINVAL;
		}
		state->dynamic_metadata.size = state->metadata.size + 4;
		state->metadata_update = true;
		break;
	default:
		DP_ERROR("unknown metadata type\n");
		return -EINVAL;
	}

	return 0;
}

static int dp_connector_atomic_set_property(
		struct drm_connector *connector,
		struct drm_connector_state *state,
		struct drm_property *property,
		uint64_t val)
{
	struct dp_connector_state *dp_conn_state;
	struct dp_connector *dp_conn;
	int ret;

	if (!connector || !state || !property) {
		DP_ERROR("invalid parameters, %pK, %pK, %pK\n",
				connector, state, property);
		return -EINVAL;
	}

	dp_conn_state = to_dp_connector_state(state);
	dp_conn = to_dp_connector(connector);

	if (property == dp_conn->hdr_metadata_property) {
		ret = dp_connector_set_hdr_metadata(dp_conn_state,
				(void *)(uintptr_t)val);
		if (ret) {
			DP_STREAM_ERROR("failed to set hdr metadata\n", dp_conn->stream->id);
			return -EINVAL;
		}
	} else if (property == dp_conn->stream_id_property) {
		DP_STREAM_WARN("stream id property is read only\n", dp_conn->stream->id);
	} else {
		DP_STREAM_ERROR("unknow property %s: %lld\n", dp_conn->stream->id, property->name, val);
		return -EINVAL;
	}

	DPU_PROPERTY_DEBUG("set property %s: %lld\n", property->name, val);

	return 0;
}

static int dp_connector_atomic_get_property(
		struct drm_connector *connector,
		const struct drm_connector_state *state,
		struct drm_property *property,
		uint64_t *val)
{
	struct dp_connector_state *dp_conn_state;
	struct dp_connector *dp_conn;

	if (!connector || !state || !property || !val) {
		DP_ERROR("invalid parameters, %pK, %pK, %pK, %pK\n",
				connector, state, property, val);
		return -EINVAL;
	}

	dp_conn = to_dp_connector(connector);
	dp_conn_state = to_dp_connector_state(state);

	if (property == dp_conn->hdr_caps_property) {
		DP_STREAM_DEBUG("get hdr caps property", dp_conn->stream->id);
		*val = dp_conn->hdr_caps_blob->base.id;
	} else if (property == dp_conn->hdr_metadata_property) {
		DP_STREAM_DEBUG("get hdr_metadata_property", dp_conn->stream->id);
		*val = 0;
	} else if (property == dp_conn->stream_id_property) {
		/* start form 1, 0 means invalid */
		*val = dp_conn->stream->id + 1;
		DP_STREAM_DEBUG("get stream id property, value:%llu\n", dp_conn->stream->id, *val);
	} else {
		DP_STREAM_ERROR("unknow property %s: %lld\n",
				dp_conn->stream->id, property->name, *val);
		return -EINVAL;
	}

	DPU_PROPERTY_DEBUG("get property %s: %lld\n", property->name, *val);

	return 0;
}

static void _dp_encoder_disable_with_black_frame(struct dp_display_stream *stream)
{
	DP_STREAM_INFO("enter\n", stream->id);

	if (stream->status.last_off) {
		dp_display_tmg_video_stream_off(stream);
		goto exit;
	}

	if (!stream->display->status.is_training_done) {
		DP_STREAM_INFO("link is not ready\n", stream->id);
		dp_display_tmg_video_stream_off(stream);
		goto exit;
	}

	dp_display_send_black_frame(stream);
	if (stream->display->feature_ctrl.lp_enable)
		kthread_queue_delayed_work(&stream->worker,
				&stream->lp_enter_work, msecs_to_jiffies(DP_LP_ENTER_DELAY_MS));

exit:
	stream->status.is_connector_enabled = false;
}

static void _dp_encoder_disable(struct dp_display_stream *stream)
{
	struct dp_display *display = stream->display;

	DP_STREAM_INFO("enter\n", stream->id);

	/* plug_out ----  screen_off */
	if (stream->status.last_off) {
		dp_display_tmg_video_stream_off(stream);
		goto exit;
	}

	/* plug_out --- screen_on --- screen_off */
	if (!display->status.is_training_done) {
		DP_STREAM_INFO("link is not ready\n", stream->id);
		dp_display_tmg_video_stream_off(stream);
		goto exit;
	}

	/* plug-in state */
	dp_display_video_stream_off(stream);
	if (display->feature_ctrl.lp_enable)
		kthread_queue_delayed_work(&stream->worker,
				&stream->lp_enter_work, msecs_to_jiffies(DP_LP_ENTER_DELAY_MS));

exit:
	stream->status.is_connector_enabled = false;
}

static void dp_encoder_atomic_disable(struct drm_encoder *encoder,
		struct drm_atomic_state *state)
{
	struct dp_encoder *dp_encoder = to_dp_encoder(encoder);
	struct dp_display_stream *stream = dp_encoder->stream;

	mutex_lock(&stream->lock);

	if (is_black_frame_enable(stream))
		_dp_encoder_disable_with_black_frame(stream);
	else
		_dp_encoder_disable(stream);

	mutex_unlock(&stream->lock);

	dp_encoder_enable_auto_cg(encoder);
}

static void _dp_encoder_enable_with_black_frame(struct dp_display_stream *stream)
{
	struct dp_display *display = stream->display;

	DP_STREAM_INFO("enter\n", stream->id);

	if (!display->status.is_training_done) {
		DP_STREAM_INFO("link is not ready\n", stream->id);
		dp_display_tmg_video_stream_on(stream);
		goto exit;
	}

	if (display->status.is_training_done && stream->status.first_on) {
		dp_display_video_stream_on(stream);
		stream->status.first_on = false;
		goto exit;
	}

	/* if low power is not entered during screen-off */
	if (display->status.is_training_done && !stream->status.first_on &&
			stream->status.is_tmg_stream_on)
		goto exit;

	/* if low power is already entered and stream is closed */
	dp_display_video_stream_on(stream);

exit:
	dp_display_video_stream_self_test(stream);
	stream->status.is_connector_enabled = true;
}

static void _dp_encoder_enable(struct dp_display_stream *stream)
{
	struct dp_display *display = stream->display;

	DP_STREAM_INFO("enter\n", stream->id);

	if (!display->status.is_training_done) {
		DP_STREAM_INFO("link is not ready\n", stream->id);
		dp_display_tmg_video_stream_on(stream);
		goto exit;
	}

	/* encoder_check() will ensure low power is exited */
	dp_display_video_stream_on(stream);

exit:
	dp_display_video_stream_self_test(stream);
	stream->status.first_on = false;
	stream->status.is_connector_enabled = true;
}

static void dp_encoder_atomic_enable(struct drm_encoder *encoder,
		struct drm_atomic_state *state)
{
	struct dp_display_stream *stream = to_dp_encoder(encoder)->stream;

	mutex_lock(&stream->lock);

	if (is_black_frame_enable(stream))
		_dp_encoder_enable_with_black_frame(stream);
	else
		_dp_encoder_enable(stream);

	mutex_unlock(&stream->lock);

	dp_encoder_disable_auto_cg(encoder);
}

static int dp_encoder_atomic_check(struct drm_encoder *encoder,
		struct drm_crtc_state *crtc_state,
		struct drm_connector_state *conn_state)
{
	struct dpu_crtc *dpu_crtc;
	struct dp_display_stream *stream;
	struct drm_display_mode *mode;
	struct dp_connector *dp_conn;
	struct dp_display *display;
	struct dp_panel *panel;
	int ret;

	if (!encoder || !crtc_state || !conn_state) {
		DP_ERROR("invalid parameters, %pK, %pK, %pK\n",
				encoder, crtc_state, conn_state);
		return -EINVAL;
	}

	if (!crtc_state->crtc) {
		DP_ERROR("invalid crtc:%pK\n", crtc_state->crtc);
		return -EINVAL;
	}

	dpu_crtc = to_dpu_crtc(crtc_state->crtc);
	dp_conn = to_dp_connector(conn_state->connector);
	display = dp_conn->display;
	stream = dp_conn->stream;
	panel = stream->panel;
	mode = &crtc_state->mode;

	DP_STREAM_DEBUG("dp encoder check\n", stream->id);

	if (!crtc_state->enable) {
		DP_STREAM_INFO("crtc new state is disabled\n", stream->id);
		return 0;
	}

	kthread_cancel_delayed_work_sync(&stream->lp_enter_work);

	mutex_lock(&stream->lock);
	/* check and exit lp mode */
	if (stream->display->status.is_lp_enabled) {
		DP_STREAM_INFO("restore from low power mode\n", stream->id);
		ret = dp_display_lp_exit(display);
		if (ret) {
			DP_STREAM_ERROR("failed to restore from low power mode, ret %d\n", stream->id, ret);
			mutex_unlock(&stream->lock);
			return ret;
		}
	}
	mutex_unlock(&stream->lock);

	/* check and prepare video config */
	dp_display_clear_video_info(stream);
	ret = dp_display_check_prepare_video_config(stream, mode);
	if (ret < 0) {
		if (ret == -EAGAIN)
			dp_hpd_reconnect(display);

		DP_STREAM_ERROR("failed to check dp video config, ret %d\n", stream->id, ret);
		return ret;
	}

	if (!stream->display->status.is_mst_enabled)
		return 0;

	return dp_mst_check_prepare_payload(display->mst, conn_state->state, conn_state->connector);
}

static void dp_encoder_destroy(struct drm_encoder *encoder)
{
	struct dp_encoder *dp_enc;

	if (!encoder) {
		DP_ERROR("invalid parameters, %pK\n", encoder);
		return;
	}

	dp_enc = to_dp_encoder(encoder);

	drm_encoder_cleanup(encoder);

	kfree(dp_enc);
}

static const struct drm_connector_helper_funcs dp_connector_helper_ops = {
	.get_modes = dp_connector_get_modes,
	.detect_ctx = dp_connector_detect_ctx,
	.mode_valid = dp_connector_mode_valid,
	.atomic_check = dp_connector_atomic_check,
};

static const struct drm_connector_funcs dp_connector_ops = {
	.reset = dp_connector_reset,
	.destroy = dp_connector_destroy,
	.fill_modes = dp_connector_fill_modes,
	.atomic_duplicate_state = dp_connector_atomic_duplicate_state,
	.atomic_destroy_state = dp_connector_atomic_destroy_state,
	.atomic_set_property = dp_connector_atomic_set_property,
	.atomic_get_property = dp_connector_atomic_get_property,
};

static const struct drm_encoder_helper_funcs dp_encoder_helper_funcs = {
	.atomic_disable = dp_encoder_atomic_disable,
	.atomic_enable = dp_encoder_atomic_enable,
	.atomic_check = dp_encoder_atomic_check,
};

static const struct drm_encoder_funcs dp_encoder_funcs = {
	.destroy = dp_encoder_destroy,
};

static void dp_connector_pre_commit(struct drm_atomic_state *state, void *data)
{
	struct drm_connector *drm_connector = data;
	struct dp_connector_state *dp_conn_state;
	struct dp_connector *dp_conn;
	struct dp_display *display;
	struct dp_display_stream *stream;
	struct dp_hw_tmg *hw_tmg;
	struct dp_hw_ctrl *hw_ctrl;
	bool obufen_updated = false;
	u32 obufen;

	dp_conn = to_dp_connector(drm_connector);
	display = dp_conn->display;
	hw_tmg = display->hw_modules.hw_tmg;
	hw_ctrl = display->hw_modules.hw_ctrl;
	stream = dp_conn->stream;

	/* only valid on f1 */
	obufen = dpu_obuf_check_obufen(DPU_OBUF_CLIENT_DP, &obufen_updated);
	/* obufen = 0 only allowed to be updated in disp off cmt (encoder_disable) */
	if (obufen_updated && obufen != 0) {
		dpu_obuf_update_obufen_cmt(DPU_OBUF_CLIENT_DP, obufen_updated);
		hw_tmg->ops->obufen_config(hw_tmg, stream->id, obufen, true);
		dp_display_line_buf_level_cfg(stream);
	}

	dp_conn_state = to_dp_connector_state(drm_connector->state);

#if IS_ENABLED(CONFIG_XRING_MITEE_SUPPORT)
	int ret = 0;
	/* trigger hdcp event while displaying first frame */
	if (stream->status.is_connector_enabled &&
			(display->status.hpd == DP_HPD_EVENT_PLUG_IN)) {
		ret = dp_hdcp_tee_client_open(display->hdcp);
		if (ret)
			DP_WARN("hdcp start failed, cannot do encryption\n");
	}
#endif

	mutex_lock(&stream->lock);
	if (stream->status.is_dptx_stream_on && stream->panel->dsc_en)
		dp_hw_ctrl_pps_upd(hw_ctrl->hw, stream->id);
	mutex_unlock(&stream->lock);
}

static void dp_connector_post_commit(struct drm_atomic_state *state, void *data)
{
	struct drm_connector *drm_connector = data;
	struct dp_connector *dp_conn;
	struct dp_connector_state *dp_conn_state;

	DP_DEBUG("dp connector id: %d\n", drm_connector->index);

	dp_conn = to_dp_connector(drm_connector);
	dp_conn_state = to_dp_connector_state(drm_connector->state);

	if (dp_conn_state->metadata_update) {
		dp_panel_config_hdr_commit(dp_conn->stream->panel, dp_conn_state);
		dp_conn_state->metadata_update = false;
	}

	DP_DEBUG("dp connector commit exit\n");
}

static __maybe_unused struct drm_property *dp_connector_create_range_property(
		struct drm_connector *connector,
		char *name, uint64_t min, uint64_t max)
{
	struct drm_property *prop;

	prop = drm_property_create_range(connector->dev, 0,
			name, min, max);
	if (!prop)
		return NULL;

	drm_object_attach_property(&connector->base, prop, 0);

	return prop;
}

static int dp_connector_create_hdr_properties(struct drm_connector *connector)
{
	struct dp_connector *dp_conn = to_dp_connector(connector);
	struct drm_property_blob *blob;
	struct drm_property *property;

	/* hdr caps blob */
	blob = drm_property_create_blob(connector->dev,
			sizeof(struct dp_hdr_caps_sink), NULL);
	if (!blob) {
		DP_ERROR("failed to create hdr_caps blob\n");
		return -ENOMEM;
	}
	dp_conn->hdr_caps_blob = blob;

	/* hdr caps property */
	property = drm_property_create(connector->dev,
			DRM_MODE_PROP_BLOB, "dp_hdr_caps", 0);
	if (!property) {
		DP_ERROR("failed to create dp_hdr_caps property\n");
		return -ENOMEM;
	}

	drm_object_attach_property(&connector->base, property,
			dp_conn->hdr_caps_blob->base.id);
	dp_conn->hdr_caps_property = property;

	/* hdr metadata property, including static and dynamic */
	property = drm_property_create_range(connector->dev, 0,
			"dp_hdr_metadata", 0, ~0);
	if (!property) {
		DP_ERROR("failed to create dp_hdr_metadata\n");
		return -ENOMEM;
	}

	drm_object_attach_property(&connector->base, property, 0);
	dp_conn->hdr_metadata_property = property;

	return 0;
}

static int dp_connector_create_properties(struct drm_connector *connector)
{
	struct dp_connector *dp_conn;
	struct drm_property *property;
	int ret;

	if (!connector) {
		DP_ERROR("invalid parameters, %pK\n", connector);
		return -EINVAL;
	}

	dp_conn = to_dp_connector(connector);

	ret = dp_connector_create_hdr_properties(connector);
	if (ret)
		return ret;

	/* stream_id property */
	property = drm_property_create_range(connector->dev, 0,
			"dp_stream_id", 0, ~0);
	if (!property) {
		DP_STREAM_ERROR("failed to create dp_steram_id property\n", dp_conn->stream->id);
		return -ENOMEM;
	}

	drm_object_attach_property(&connector->base, property, 0);
	dp_conn->stream_id_property = property;

	return 0;
}

static struct drm_connector *dp_connector_init(struct drm_device *drm_dev,
		struct dp_display *display, u8 id)
{
	struct dp_encoder *dp_enc;
	struct dp_connector *dp_conn;
	int ret;

	dp_enc = kzalloc(sizeof(*dp_enc), GFP_KERNEL);
	if (!dp_enc)
		return ERR_PTR(-ENOMEM);

	dp_conn = kzalloc(sizeof(*dp_conn), GFP_KERNEL);
	if (!dp_conn) {
		kfree(dp_enc);
		return ERR_PTR(-ENOMEM);
	}

	dp_enc->base.possible_crtcs = BIT(MAX_CRTC_COUNT) - 1;

	drm_encoder_helper_add(&dp_enc->base,
			&dp_encoder_helper_funcs);

	ret = drm_encoder_init(drm_dev, &dp_enc->base,
			&dp_encoder_funcs,
			DRM_MODE_ENCODER_TMDS, NULL);
	if (ret) {
		DP_ERROR("failed to init drm encoder\n");
		goto fail;
	}

	ret = drm_connector_init(drm_dev, &dp_conn->base,
			&dp_connector_ops,
			DRM_MODE_CONNECTOR_DisplayPort);
	if (ret) {
		DP_ERROR("failed to init drm connector\n");
		goto connector_fail;
	}

	dp_conn->base.helper_private = &dp_connector_helper_ops;

	ret = drm_connector_attach_encoder(&dp_conn->base,
			&dp_enc->base);
	if (ret) {
		DP_ERROR("failed to attach encoder\n");
		goto attach_fail;
	}

	ret = dp_connector_create_properties(&dp_conn->base);
	if (ret) {
		DPU_ERROR("failed to create properties, ret %d\n", ret);
		goto attach_fail;
	}

	ret = dpu_kms_post_commit_cb_register(drm_dev,
			&dp_connector_post_commit, &dp_conn->base);
	if (ret) {
		DP_ERROR("failed to register post commit cb, ret %d\n", ret);
		goto attach_fail;
	}

	ret = dpu_kms_pre_commit_cb_register(drm_dev,
			&dp_connector_pre_commit, &dp_conn->base);
	if (ret) {
		DP_ERROR("failed to register pre commit cb, ret %d\n", ret);
		goto pre_cb_fail;
	}

	dp_conn->encoder = &dp_enc->base;
	dp_conn->display = display;
	dp_conn->stream = display->streams[id];
	dp_enc->stream = display->streams[id];
	display->streams[id]->connector = &dp_conn->base;

	return &dp_conn->base;

pre_cb_fail:
	dpu_kms_post_commit_cb_unregister(drm_dev, &dp_connector_post_commit);
attach_fail:
	drm_connector_cleanup(&dp_conn->base);
connector_fail:
	drm_encoder_cleanup(&dp_enc->base);
fail:
	kfree(dp_conn);
	kfree(dp_enc);
	return ERR_PTR(ret);
}

static int __dp_connector_init(struct drm_device *drm_dev, struct dp_display *display)
{
	struct drm_connector *connector;
	int i;

	for (i = 0; i < display->max_stream_count; i++) {

		connector = dp_connector_init(drm_dev, display, i);
		if (IS_ERR_OR_NULL(connector)) {
			DP_ERROR("failed to init dp connector\n");
			return PTR_ERR(connector);
		}

		display->connectors[i] = connector;
		DP_INFO("display->connectors[%d]:%p\n", i, display->connectors[i]);
	}

	return 0;
}

static int dp_bind(struct device *dev, struct device *master, void *data)
{
	struct platform_device *pdev;
	struct dp_display *display;
	struct drm_device *drm_dev;
	struct drm_dp_aux *drm_aux;
	int ret;

	DP_DEBUG("dp bind\n");

	pdev = to_platform_device(dev);
	display = platform_get_drvdata(pdev);
	drm_dev = dev_get_drvdata(master);

	drm_aux = &display->aux->base;
	drm_aux->name = "dp_aux";
	drm_aux->dev = dev;
	drm_aux->drm_dev = drm_dev;
	drm_aux->transfer = dp_aux_transfer;
	drm_dp_aux_register(drm_aux);

	ret = __dp_connector_init(drm_dev, display);
	if (ret)
		return ret;

	display->drm_dev = drm_dev;

	ret = dp_mst_mgr_init(display);
	if (ret) {
		drm_dp_aux_unregister(&display->aux->base);
		return ret;
	}

	return 0;
}

static void dp_unbind(struct device *dev, struct device *master, void *data)
{
	struct dp_display *display;

	DP_DEBUG("dp unbind\n");

	display = platform_get_drvdata(to_platform_device(dev));

	dp_mst_mgr_deinit(display->mst);

	drm_dp_aux_unregister(&display->aux->base);

	memset(display->connectors, 0, sizeof(display->connectors));
}

static const struct component_ops dp_component_ops = {
	.bind = dp_bind,
	.unbind = dp_unbind,
};

int dp_drm_init(struct platform_device *pdev)
{
	return component_add(&pdev->dev, &dp_component_ops);
}

void dp_drm_deinit(struct platform_device *pdev)
{
	component_del(&pdev->dev, &dp_component_ops);
}
