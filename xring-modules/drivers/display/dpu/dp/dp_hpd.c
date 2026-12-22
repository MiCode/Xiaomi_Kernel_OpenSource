// SPDX-License-Identifier: GPL-2.0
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

#include <linux/types.h>
#include <linux/kobject.h>
#include <linux/slab.h>
#include <drm/drm_file.h>
#include <soc/xring/doze.h>
#include <dt-bindings/xring/common/pm/include/sys_doze.h>
#include <drm/display/drm_dp_mst_helper.h>
#include <soc/xring/xr_usbdp_event.h>
#include <linux/ktime.h>
#include "dp_connector.h"
#include "dpu_log.h"
#include "dp_display.h"
#include "dp_hpd.h"
#include "dp_link.h"
#include "dpu_obuf.h"
#include "dp_mst.h"

#define HPD_EVENT_SIZE                                32
#define DP_DEVICE_SERVICE_IRQ_VECTOR                  0x201
#define DP_DSC_STATUS                                 0x20f
#define DP_CP_IRQ                                     (1 << 2)
#define DP_UEVENT_REPORT_DELAY_MS                     10

/* reverse process of dp_mst_video_pbn() */
static inline u64 __maxpclk_khz_mst(bool fec_en, u32 pbn, u32 color_depth)
{
	return fec_en ?
			((u64)pbn * 540 * 97 * 125) / (color_depth * 1006) :
			((u64)pbn * 54000 * 125) / (color_depth * 1006);
}

/* for sst */
static inline u64 __maxpclk_khz_sst(bool fec_en, u32 lane_count, u32 link_rate_mbps, u32 color_depth)
{
	return fec_en ?
			/* (800 * (u64)lane_count * link_rate_mbps * 976) / (color_depth * 1000) */
			(4 * (u64)lane_count * link_rate_mbps * 976) / (color_depth * 5) :
			(800 * (u64)lane_count * link_rate_mbps) / color_depth;
}

/* according link training result to calculate the max pixel clock allowed */
static void dp_hpd_update_maxpclk_sst(struct dp_display_stream *stream)
{
	struct dp_link_phy_status *phy_status = &stream->display->link->phy_status;

	stream->status.maxpclk_khz = __maxpclk_khz_sst(
			phy_status->fec_en,
			phy_status->lane_count,
			phy_status->link_rate_mbps,
			24);

	stream->status.dsc_maxpclk_khz = __maxpclk_khz_sst(
			phy_status->fec_en,
			phy_status->lane_count,
			phy_status->link_rate_mbps,
			8);

	DP_STREAM_INFO("maxpclk: %llukhz, dsc_maxpclk: %llukhz\n", stream->id,
			stream->status.maxpclk_khz, stream->status.dsc_maxpclk_khz);
}

static void dp_hpd_update_maxpclk_mst(struct dp_display *display)
{
	struct dp_link_phy_status *phy_status;
	struct dp_connector *dp_conn;
	int i;

	phy_status = &display->link->phy_status;

	for_each_connected_dp_connector(display, dp_conn, i) {
		struct dp_display_stream *stream = dp_conn->stream;
		u32 pbn = min_t(u32,
				dp_conn->port->full_pbn,
				display->mst->avail_slot_count * display->mst->pbn_per_slot);

		stream->status.maxpclk_khz = __maxpclk_khz_mst(
				phy_status->fec_en, pbn, 24);

		stream->status.dsc_maxpclk_khz = __maxpclk_khz_mst(
				phy_status->fec_en, pbn, 8);

		DP_STREAM_INFO("maxpclk: %llukhz, dsc_maxpclk: %llukhz\n", stream->id,
				stream->status.maxpclk_khz, stream->status.dsc_maxpclk_khz);
	}
}

static void dp_hpd_update_maxpclk(struct dp_display *display)
{
	if (display->status.is_mst_enabled)
		dp_hpd_update_maxpclk_mst(display);
	else
		dp_hpd_update_maxpclk_sst(to_dp_connector(display->connectors[0])->stream);
}

static int dp_hpd_reset_monitor(struct dp_display *display)
{
	int max_retry = 3, i = 0;
	int ret = 0;

	ret = drm_dp_dpcd_writeb(&display->aux->base, DP_SET_POWER, DP_SET_POWER_D3);
	if (ret != 1) {
		DP_WARN("failed to set sink power mode to D3\n");
		return 0;
	}

	while (++i <= max_retry) {
		DPU_MDELAY(10);
		ret = drm_dp_dpcd_writeb(&display->aux->base, DP_SET_POWER, DP_SET_POWER_D0);
		if (ret == 1)
			break;
	}
	if (i == max_retry) {
		DP_INFO("failed to set sink power mode to P0\n");
		return -EINVAL;
	}

	return 0;
}

/* TODO: fix audio video stream id */
static void dp_hpd_send_event(struct dp_display *display, bool is_hpd_high)
{
	struct drm_device *dev = display->drm_dev;
	struct dp_connector *dp_conn;
	char event[HPD_EVENT_SIZE];
	bool is_audio_exist;
	char *envp[2];
	int i;

	for_each_connected_dp_connector(display, dp_conn, i) {
		dp_conn->is_audio_connected  = is_hpd_high &&
				dp_conn->stream->panel->sink_caps.audio_blk.basic_audio_supported;
	}

	is_audio_exist = display->streams[0]->panel->sink_caps.audio_blk.basic_audio_supported
			&& is_hpd_high;

	/* notify HWC for dp plug event*/
	snprintf(event, HPD_EVENT_SIZE, "DP_HPD=%d, DP_AUDIO=%d", is_hpd_high, is_audio_exist);

	envp[0] = event;
	envp[1] = NULL;

	kobject_uevent_env(&dev->primary->kdev->kobj, KOBJ_CHANGE, envp);

	DP_INFO("send uevent: DP_HPD=%d, DP_AUDIO=%d\n", is_hpd_high, is_audio_exist);

	/* notify audio driver if sink supports audio */
	if (display->streams[0]->panel->sink_caps.audio_blk.basic_audio_supported
			&& display->audio_cb != NULL && display->audio_cb->audio_notify != NULL)
		display->audio_cb->audio_notify(display->audio_priv_data, is_hpd_high);
}

static void dp_hpd_delayed_work_handle(struct kthread_work *work)
{
	struct kthread_delayed_work *delayed_work = container_of(work, struct kthread_delayed_work, work);
	struct dp_hpd *hpd = container_of(delayed_work, struct dp_hpd, delayed_work);
	struct dp_display *display = hpd->display;
	struct dp_mst *mst = hpd->display->mst;
	struct dp_connector *dp_conn;
	u8 mst_cap_probe_cnt = 10;
	bool mst_cap;
	int ret = 0;
	int i = 0;

	dp_display_stream_lock_get(display);

	display->status.is_mst_enabled = false;

	for (i = 0; i < mst_cap_probe_cnt; i++) {
		mst_cap = drm_dp_read_mst_cap(&display->aux->base, display->link->dpcd_caps);
		if (mst_cap)
			break;
	}

	if (display->feature_ctrl.mst_enable && mst_cap) {
		dp_hw_ctrl_mst_en(display->hw_modules.hw_ctrl->hw, true);
		/* start link device probe */
		ret = drm_dp_mst_topology_mgr_set_mst(&mst->mst_mgr, true);
		if (ret) {
			dp_hw_ctrl_mst_en(display->hw_modules.hw_ctrl->hw, false);
			DP_ERROR("failed to enable sink mst mode\n");
			goto post;
		}

		/* wait link probe work done */
		flush_work(&mst->mst_mgr.work);

		DP_INFO("MST topology probe work done, MST is enabled\n");
		display->status.is_mst_enabled = true;
		display->feature_ctrl.lp_enable = false;
		mst->pbn_per_slot = dp_mst_slot_pbn(
				display->link->phy_status.lane_count,
				display->link->phy_status.link_rate);
	}

post:
	/* determine the connector connected status and aux */
	if (display->status.is_mst_enabled) {
		for_each_connected_dp_connector(display, dp_conn, i) {
			dp_conn->stream->panel->aux = &dp_conn->port->aux;
			dp_conn->stream->status.first_on = true;
		}
	} else {
		dp_conn = to_dp_connector(display->connectors[0]);

		dp_conn->is_connected = true;
		dp_conn->stream->panel->aux = &dp_conn->display->aux->base;
		dp_conn->stream->status.first_on = true;

		/* avoid sst connector is unregistered between mst and sst switch */
		if (drm_connector_is_unregistered(&dp_conn->base)) {
			dp_conn->base.registration_state = DRM_CONNECTOR_INITIALIZING;
			drm_connector_register(&dp_conn->base);
			DP_INFO("register connector:%p - %s, register_state:%d",
					&dp_conn->base, dp_conn->base.name, dp_conn->base.registration_state);
		}
	}

	/* get edid */
	for_each_connected_dp_connector(display, dp_conn, i) {
		dp_conn->stream->status.is_lp_rdy = false;

		ret = dp_panel_get_edid(dp_conn->stream->panel);
		if (ret) {
			DP_STREAM_ERROR("failed to get edid\n", dp_conn->stream->id);
			goto fail;
		}

		/* get other caps */
		ret = dp_panel_get_caps(dp_conn->stream->panel);
		if (ret)
			DP_STREAM_WARN("failed to get panel caps, ret %d\n", dp_conn->stream->id, ret);
	}

	dp_hpd_update_maxpclk(display);

	dp_hpd_send_event(hpd->display, true);
	complete(&hpd->off_completed);

	dp_display_stream_lock_put(display);
	return;

fail:
	if (display->status.is_mst_enabled) {
		for_each_dp_connector(display, dp_conn, i) {
			dp_conn->is_connected = false;

			if (dp_conn->is_used) {
				drm_dp_mst_put_port_malloc(dp_conn->port);
				dp_conn->port = NULL;
				dp_conn->is_used = false;
			}
		}

		drm_dp_mst_topology_mgr_set_mst(&mst->mst_mgr, false);
		flush_work(&mst->mst_mgr.delayed_destroy_work);
		dp_hw_ctrl_mst_en(display->hw_modules.hw_ctrl->hw, false);
		DP_INFO("flush destroy work done\n");
		display->status.is_mst_enabled = false;
	} else {
		dp_conn = to_dp_connector(display->connectors[0]);
		dp_conn->is_connected = false;
	}

	dp_display_stream_lock_put(display);
}

static int dp_hpd_irq_check_dsc_status(struct dp_display *display)
{
	struct drm_dp_aux *aux = &display->aux->base;
	u8 dsc_status;
	int ret = 0;

	if (display->streams[0]->panel->sink_caps.dpcd_version < DP_DPCD_REV_14)
		return 0;

	ret = drm_dp_dpcd_readb(aux, DP_DSC_STATUS, &dsc_status);
	if (ret != 1) {
		DP_WARN("failed to read dpcd DSC STATUS, ret %d\n", ret);
		return 0;
	}

	if ((dsc_status & 0x7) != 0) {
		DP_WARN("rc buffer under-run: %u\n", GET_BIT_VAL(dsc_status, 0));
		DP_WARN("rc buffer overflow: %u\n", GET_BIT_VAL(dsc_status, 1));
		DP_WARN("chunk length error: %u\n", GET_BIT_VAL(dsc_status, 2));

		drm_dp_dpcd_writeb(aux, DP_DSC_STATUS, 0x7);

		return -EINVAL;
	}

	return 0;
}

static void dp_hpd_try_irq_downgrade_rate(struct dp_display *display)
{
	struct dp_display_stream *stream = display->streams[0];
	ktime_t now = ktime_get();

	if (!stream->panel->edid)
		return;

	if (ktime_to_ms(ktime_sub(now, display->hpd->last_irq_time)) < 5000 &&
			stream->panel->panel_id == display->hpd->panel_id)
		display->hpd->irq_downgrade_flag = true;

	display->hpd->last_irq_time = now;
	display->hpd->panel_id = stream->panel->panel_id;
}

/* TODO: add stream id extension */
static int dp_handle_sink_request(struct dp_display *display)
{
	struct dp_display_stream *stream = display->streams[0];
	struct drm_dp_aux *aux = &display->aux->base;
	struct dp_link *link = display->link;
	struct dp_hw_ctrl *hw_ctrl = display->hw_modules.hw_ctrl;
	struct dp_link_irq_vector *vec = &link->irq_vector;
	struct arm_smccc_res res = {0};
	int ret;

	if (display->status.is_lp_enabled) {
		DP_INFO("lpm is enabled, skip sink irq\n");
		return 0;
	}

	/* read and parse irq vector */
	ret = link->funcs->parser_sink_irq_vector(link);
	if (ret) {
		DP_WARN("failed to parser sink irq vector\n");
		return ret;
	}

	if (vec->cp_irq_flag) {
		ret = drm_dp_dpcd_writeb(aux, DP_DEVICE_SERVICE_IRQ_VECTOR,
				DP_CP_IRQ);
		if (ret != 1) {
			DP_ERROR("failed to read IRQ_VECTOR, ret %d\n", ret);
			return ret;
		}

		arm_smccc_smc(FID_BL31_DPU_DP_CP_IRQ_SET,
				0, 0, 0, 0, 0, 0, 0, &res);
		if (res.a0) {
			DP_ERROR("failed to set cp_irq\n");
			return -EBUSY;
		}
	}

	if (vec->auto_test_flag) {
		/**
		 * in current implementation, we just set test lane count and link rate,
		 * instead of starting a new link training.
		 */
		if (vec->auto_test.test_training_flag) {
			u8 lane_count = vec->auto_test.test_lane_count;
			u8 link_rate = vec->auto_test.test_link_rate;

			hw_ctrl->ops->set_per_lane_power_mode(hw_ctrl, PHY_POWERDOWN_STATE_POWER_ON);
			ret = hw_ctrl->ops->set_lane_count_link_rate(hw_ctrl, lane_count, link_rate);
			if (ret) {
				DP_ERROR("failed to set lane count, link rate\n");
				return ret;
			}

			link->phy_status.lane_count = lane_count;
			link->phy_status.link_rate = link_rate;

			hw_ctrl->ops->enable_video_transfer(hw_ctrl->hw, 0, false);
			hw_ctrl->ops->set_pattern(hw_ctrl->hw, TPS_IDLE);

			drm_dp_dpcd_writeb(&link->aux->base, DP_TEST_RESPONSE, DP_TEST_ACK);

			DP_INFO("irq reset lane count to be: %hhu, link rate to be: %s\n",
					lane_count, to_link_rate_str(link_rate));
		}

		if (vec->auto_test.test_pattern_flag) {
			dp_link_set_vswing_preemp(link);

			if (vec->auto_test.test_pattern == TPS_CUSTOMPAT)
				hw_ctrl->ops->set_80b_custom_pattern(hw_ctrl->hw, DP_CUSTOM_PATTERN_CUS,
						vec->auto_test.test_cus_pattern_80b);

			hw_ctrl->ops->set_pattern(hw_ctrl->hw, vec->auto_test.test_pattern);

			drm_dp_dpcd_writeb(&link->aux->base, DP_TEST_RESPONSE, DP_TEST_ACK);

			DP_INFO("irq req set vswing level: %d %d %d %d\n",
					link->phy_status.swing_level[0], link->phy_status.swing_level[1],
					link->phy_status.swing_level[2], link->phy_status.swing_level[3]);
			DP_INFO("irq req set preemp level: %d %d %d %d\n",
					link->phy_status.preemp_level[0], link->phy_status.preemp_level[1],
					link->phy_status.preemp_level[2], link->phy_status.preemp_level[3]);
			DP_INFO("irq req send pattern: %hhu\n", vec->auto_test.test_pattern);
		}

		return 0;
	}

	if (stream->status.is_dsc_enabled && stream->status.is_tmg_stream_on
			&& dp_hpd_irq_check_dsc_status(display)) {
		DP_INFO("check dsc status failed\n");
		dp_panel_add_bad_dsc_mode(stream->panel);

		/* reconnect */
		if (!display->hpd->irq_reconn_flag) {
			display->hpd->irq_reconn_flag = true;
			DP_INFO("reconnect\n");
			dp_hpd_reconnect(display);
		}

		return 0;
	}

	if (!link->funcs->check_link_status(link)) {
		DP_WARN("link status is not ready\n");

		dp_hpd_try_irq_downgrade_rate(display);

		/* reconnect */
		if (!display->hpd->irq_reconn_flag) {
			display->hpd->irq_reconn_flag = true;
			DP_INFO("reconnect\n");
			dp_hpd_reconnect(display);
		}
	}

	return 0;
}

static int dp_hpd_link_on(struct dp_hpd *hpd)
{
	struct dp_display *display = hpd->display;
	struct dp_link *link = display->link;
	int ret;

	ret = dp_hpd_reset_monitor(hpd->display);
	if (ret) {
		DP_ERROR("failed to reset monitor, ret %d\n", ret);
		return ret;
	}

	/* read sink capabilites and start link training */
	ret = link->funcs->get_link_caps(link);
	if (ret) {
		DP_ERROR("failed to get dpcd caps, ret %d\n", ret);
		return ret;
	}

	/**
	 * If any lttprs exist on link, set to transparent mode explicitly.
	 * Although DP 1.4spec suggests lttprs to set transparent mode by default,
	 * some devices may behave wrong mode if the mode isn`t set explicitly by TX.
	 */
	if (drm_dp_lttpr_count(link->lttpr_common_dpcd)) {
		if (drm_dp_dpcd_writeb(&link->aux->base, DP_PHY_REPEATER_MODE,
				DP_PHY_REPEATER_MODE_TRANSPARENT) < 1)
			DP_WARN("failed to set phy repeater mode to transparent mode\n");
	}

	dp_display_prepare_link_param(display);

	return link->funcs->start_link_training(link);
}

static void __plug_in(struct dp_hpd *hpd)
{
	struct dp_display *display = hpd->display;

	if (display->power->funcs->hardware_prepare(display->power))
		goto exit;

	display->status.is_lp_enabled = false;

	/* setup link connection */
	if (dp_hpd_link_on(hpd))
		goto exit;

	display->status.is_training_done = true;
	dpu_obuf_scene_trigger_dp_plug(DPU_OBUF_SCENE_DP_PLUG_IN);

	/* dpu operation */
	sys_state_doz2nor_vote(VOTER_DOZAP_DP);

	/* send event to userspace */
	kthread_queue_delayed_work(&hpd->worker, &hpd->delayed_work,
			msecs_to_jiffies(DP_UEVENT_REPORT_DELAY_MS));

exit:
	display->status.hpd = DP_HPD_EVENT_PLUG_IN;
}

static void dp_hpd_handle_plug_in(struct dp_hpd *hpd)
{
	struct dp_display *display = hpd->display;

	if (display->status.hpd == DP_HPD_EVENT_PLUG_IN) {
		DP_INFO("DP is already plugged in\n");
		return;
	}

	DP_INFO("DP is plugged in\n");

	dp_display_stream_lock_get(display);
	__plug_in(hpd);
	dp_display_stream_lock_put(display);
}

static inline void dp_hpd_release_obuf(void)
{
	bool obufen_updated;

	(void)dpu_obuf_check_obufen(DPU_OBUF_CLIENT_DP, &obufen_updated);
	dpu_obuf_update_obufen_cmt(DPU_OBUF_CLIENT_DP, obufen_updated);
	dpu_obuf_update_obufen_done(DPU_OBUF_CLIENT_DP);
}

static void __plug_out(struct dp_hpd *hpd)
{
	struct dp_display *display = hpd->display;
	struct dp_mst *mst = display->mst;
	struct dp_connector *dp_conn;
	int i;

	if (!display->status.is_training_done) {
		display->power->funcs->hardware_release(display->power);
		goto exit;
	}

	dpu_obuf_scene_trigger_dp_plug(DPU_OBUF_SCENE_DP_PLUG_OUT); /* should before send uevent */

	for_each_connected_dp_connector(display, dp_conn, i) {
		struct dp_display_stream *stream = dp_conn->stream;

		/* first screen-on frame is not committed */
		if (stream->status.first_on) {
			stream->status.first_on = false;
			continue;
		}

		/* screen-on frame is already committed */
		if (stream->status.is_connector_enabled) {
			stream->status.last_off = true;
			dp_display_dptx_video_stream_off(stream);
			continue;
		}

		/* screen-off frame is already committed */
		if (!stream->status.is_connector_enabled) {
			if (stream->status.is_tmg_stream_on)
				dp_display_tmg_video_stream_off(stream);

			/* TODO: */
			/* release the only obuf of current stream */
			dp_hpd_release_obuf();
		}
	}

	/* destroy payload, clear payload table */
	if (hpd->display->status.is_mst_enabled) {
		for_each_dp_connector(display, dp_conn, i) {
			dp_conn->is_connected = false;

			if (dp_conn->is_used) {
				dp_mst_release_time_slot_without_swap(mst, dp_conn->port);
				dp_mst_remove_payload_without_swap(mst, dp_conn->port);

				drm_dp_mst_put_port_malloc(dp_conn->port);
				dp_conn->port = NULL;
				dp_conn->is_used = false;
			}
		}
		dp_mst_update_source_payload_table(mst, get_topology_state(mst));

		mst->avail_slot_count = 63;
		drm_dp_mst_topology_mgr_set_mst(&mst->mst_mgr, false);
		flush_work(&mst->mst_mgr.delayed_destroy_work);
		DP_INFO("wait mst delayed destroy work done\n");
		display->status.is_mst_enabled = false;
	}

	if (!display->status.is_lp_enabled)
		display->power->funcs->hardware_release(display->power);

	hpd->irq_reconn_flag = false;
	display->status.is_training_done = false; /* should before send uevent */

	/* dpu operation */
	sys_state_doz2nor_unvote(VOTER_DOZAP_DP);

	dp_hpd_send_event(display, false);

exit:
	display->status.hpd = DP_HPD_EVENT_PLUG_OUT;
#if IS_ENABLED(CONFIG_XRING_MITEE_SUPPORT)
	/* exit hdcp event */
	dp_hdcp_tee_client_close(display->hdcp);
#endif
}

static void dp_hpd_handle_plug_out(struct dp_hpd *hpd)
{
	struct dp_display *display = hpd->display;
	struct dp_connector *dp_conn;
	int i;

	if (display->status.hpd == DP_HPD_EVENT_PLUG_OUT) {
		DP_INFO("DP is already plugged out\n");
		return;
	}
	DP_INFO("DP is plugged out\n");

	/* if hpd=1 uevent is not reported yet, cancel it */
	kthread_cancel_delayed_work_sync(&hpd->delayed_work);

	/* if low power is not entered after screen-off, cancel it */
	for_each_connected_dp_connector(display, dp_conn, i) {
		kthread_cancel_delayed_work_sync(&dp_conn->stream->lp_enter_work);
	}

	dp_display_stream_lock_get(display);
	__plug_out(hpd);
	dp_display_stream_lock_put(display);
}

static void dp_hpd_handle_irq(struct dp_hpd *hpd)
{
	struct dp_display *display = hpd->display;
	int ret;

	if (display->status.hpd == DP_HPD_EVENT_PLUG_OUT) {
		DP_INFO("DisplayPort is not connected, irq is invalid\n");
		return;
	}
	DP_INFO("DisplayPort hpd irq is triggered\n");

	dp_display_stream_lock_get(display);
	ret = dp_handle_sink_request(display);
	dp_display_stream_lock_put(display);
	if (ret)
		DP_ERROR("Unable to handle sink request %d\n", ret);
}

void dp_hpd_handle_event(struct dp_hpd *hpd, enum dp_hpd_event hpd_event)
{
	switch (hpd_event) {
	case DP_HPD_EVENT_PLUG_IN:
		dp_hpd_handle_plug_in(hpd);
		break;
	case DP_HPD_EVENT_PLUG_OUT:
		dp_hpd_handle_plug_out(hpd);
		break;
	case DP_HPD_EVENT_IRQ:
		dp_hpd_handle_irq(hpd);
		break;
	default:
		DP_ERROR("unknown DP_HPD_EVENT_TYPE %d\n", hpd_event);
	}
}

void dp_hpd_reconnect(struct dp_display *display)
{
	xr_usb_queue_dp_hpd(display->xr_usb, DP_HPD_EVENT_PLUG_OUT);
	DPU_MDELAY(100);
	xr_usb_queue_dp_hpd(display->xr_usb, DP_HPD_EVENT_PLUG_IN);
}

int dp_hpd_init(struct dp_display *display, struct dp_hpd **hpd)
{
	struct dp_hpd *dp_hpd;
	int ret = 0;

	dp_hpd = kzalloc(sizeof(*dp_hpd), GFP_KERNEL);
	if (!dp_hpd)
		return -ENOMEM;

	dp_hpd->last_irq_time = ktime_get();

	init_completion(&dp_hpd->off_completed);

	kthread_init_worker(&dp_hpd->worker);
	dp_hpd->worker_task = kthread_run(kthread_worker_fn, &dp_hpd->worker, "dp_hpd_uevent_worker");
	if (IS_ERR_OR_NULL(dp_hpd->worker_task)) {
		DP_ERROR("failed to create dp hpd uevent thread\n");
		ret = PTR_ERR(dp_hpd->worker_task);
		goto err_work;
	}

	kthread_init_delayed_work(&dp_hpd->delayed_work, dp_hpd_delayed_work_handle);

	dp_hpd->display = display;
	*hpd = dp_hpd;

	return 0;

err_work:
	kfree(dp_hpd);
	return ret;
}

void dp_hpd_deinit(struct dp_hpd *hpd)
{
	kthread_flush_worker(&hpd->worker);
	kthread_stop(hpd->worker_task);
	kfree(hpd);
}
