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

#include <linux/list.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/mod_devicetable.h>
#include <linux/platform_device.h>
#include <linux/version.h>
#include <soc/xring/xr_usbdp_event.h>
#include "dp_display.h"
#include "dp_parser.h"
#include "dpu_log.h"
#include "dp_connector.h"
#include "dpu_obuf.h"
#include "dp_mst.h"
#include "dpu_power_mgr.h"
#include "dpu_dsc_helper.h"
#include "dpu_dts_desc.h"
#if IS_ENABLED(CONFIG_SWITCH_FSA4480)
#include <soc/xring/fsa4480-i2c.h>
#endif
#include "dpu_module_drv.h"
#ifndef DP_DRV_NAME
#define DP_DRV_NAME "xring-dp-display"
#endif

static struct dp_display *s_display;

struct dp_display *dp_display_get(void)
{
	return s_display;
}

static int __maybe_unused dp_handle_hpd_event(enum dp_hpd_event hpd_event)
{
	struct dp_display *display;

	display = dp_display_get();
	if (display == NULL) {
		DP_ERROR("dp device is not prepared yet\n");
		return -EBUSY;
	}

	if (hpd_event < 0 || hpd_event >= DP_HPD_EVENT_MAX) {
		DP_ERROR("invalid parameter of hpd_event %d\n", hpd_event);
		return -EINVAL;
	}

	if (display->power->state != DP_POWER_STATE_ON) {
		DP_ERROR("displayport hardware module is in power-off state\n");
		return -EBUSY;
	}

	dp_hpd_handle_event(display->hpd, hpd_event);

	return 0;
}

int dp_manage_power(bool power_on, enum dp_orientation orientation, unsigned int usb_combo_mode)
{
	struct dp_display *display;
	enum dp_combo_mode combo_mode;
#if IS_ENABLED(CONFIG_SWITCH_FSA4480)
	enum fsa_function event = FSA_USBC_DISPLAYPORT_DISCONNECTED;
	int rc = 0;
#endif

	display = dp_display_get();
	if (display == NULL) {
		DP_ERROR("dp device is not prepared yet\n");
		return -EBUSY;
	}

	if (!power_on) {
		display->power->funcs->off(display->power);
		return 0;
	}

	if (orientation != DP_ORIENTATION_OBSERVE
			&& orientation != DP_ORIENTATION_RESERVE) {
		DP_ERROR("invalid parameter of orientation %d", orientation);
		return -EINVAL;
	}

	if (usb_combo_mode == DP_MODE) {
		combo_mode = DP_COMBO_MODE_DP4;
	} else if (usb_combo_mode == USBDP_MODE) {
		combo_mode = DP_COMBO_MODE_DP2;
	} else {
		DP_ERROR("invalid parameter of combo mode %u", usb_combo_mode);
		return -EINVAL;
	}

	display->status.combo_mode = combo_mode;
	display->status.orientation = orientation;
	DP_INFO("set dp combo mode: %s, orientation: %s\n",
			combo_mode == DP_COMBO_MODE_DP2 ? "combo" : " dp only",
			orientation == DP_ORIENTATION_OBSERVE ? "observe" : "reserve");
#if IS_ENABLED(CONFIG_SWITCH_FSA4480)
	if (orientation == DP_ORIENTATION_OBSERVE)
		event = FSA_USBC_ORIENTATION_CC1;
	else
		event = FSA_USBC_ORIENTATION_CC2;
	DP_INFO("orientation=%d, event=%d\n", orientation, event);
	rc = fsa4480_switch_event_set(event);
	if (rc)
		DP_ERROR("failed to configure fsa4480 i2c device (%d)\n", rc);
#endif

	dp_hw_sctrl_set_g_combo_mode(combo_mode);
	dp_hw_sctrl_set_g_orientation(orientation);

	return display->power->funcs->on(display->power);
}

void dp_display_prepare_link_param(struct dp_display *display)
{
	struct dp_link_caps_sink *link_caps = &display->link->link_caps;
	struct dp_link_phy_param *dst_param = &display->link->phy_param;

	/* device-tree pre-defined */
	dp_link_reset_to_default_param(display->link);

	/* sink caps limitation */
	dst_param->fec_en &= link_caps->fec_supported;
	dst_param->ssc_en &= link_caps->ssc_supported;
	DP_INFO("DP SSC link caps supported: %d\n", link_caps->ssc_supported);

	dst_param->enhance_frame_en &= link_caps->enhance_frame_supported;
	dst_param->eq_pattern = link_caps->tps4_supported ? TPS_TPS4 :
			(link_caps->tps3_supported ? TPS_TPS3 : TPS_TPS2);
	dst_param->init_lane_count = min_t(u8,
			dst_param->init_lane_count, link_caps->max_lane_count);
	dst_param->init_link_rate = min_t(u8,
			dst_param->init_link_rate, link_caps->max_link_rate);

	dst_param->init_lane_count = min_t(u8,
			dst_param->init_lane_count,
			display->status.combo_mode == DP_COMBO_MODE_DP4 ? 4 : 2);

	/* irq downgrade trigger */
	if (!display->status.is_mst_enabled && display->hpd->irq_downgrade_flag &&
			display->streams[0]->panel->panel_id == display->hpd->panel_id) {
		DP_INFO("irq link_rate downgrade triggered\n");
		display->hpd->irq_downgrade_flag = false;
		dst_param->init_link_rate = (dst_param->init_link_rate == DP_LINK_RATE_RBR) ?
				DP_LINK_RATE_RBR : dst_param->init_link_rate - 1;
	}
}

void dp_display_stream_lock_get(struct dp_display *display)
{
	struct dp_connector *dp_conn;
	int i;

	for_each_dp_connector(display, dp_conn, i) {
		mutex_lock(&dp_conn->stream->lock);
	}
}

void dp_display_stream_lock_put(struct dp_display *display)
{
	struct dp_connector *dp_conn;
	int i;

	for_each_dp_connector(display, dp_conn, i) {
		mutex_unlock(&dp_conn->stream->lock);
	}
}

void dp_display_try_lp_enter(struct dp_display *display)
{
	struct dp_connector *dp_conn;
	struct dp_power *power;
	int i;

	power = display->power;

	/* ensure all connected connectors are in lp ready state */
	for_each_connected_dp_connector(display, dp_conn, i) {
		/* if any stream is not in lp ready, return */
		if (!dp_conn->stream->status.is_lp_rdy)
			return;
	}

	for_each_connected_dp_connector(display, dp_conn, i) {
		struct dp_display_stream *stream = dp_conn->stream;

		if (is_black_frame_enable(stream))
			dp_display_dptx_video_stream_off(stream);
	}

	drm_dp_dpcd_writeb(&display->aux->base, DP_SET_POWER, DP_SET_POWER_D3);
	DPU_MDELAY(100);

	power->funcs->hardware_release(power);

	for_each_connected_dp_connector(display, dp_conn, i) {
		struct dp_hw_tmg *hw_tmg = display->hw_modules.hw_tmg;
		struct dp_display_stream *stream = dp_conn->stream;

		if (is_black_frame_enable(stream)) {
			hw_tmg->ops->enable(hw_tmg->hw[stream->id], false);
			dp_display_ipi_clock_off(stream);
			dpu_power_put_helper(BIT(DPU_PARTITION_0));
			stream->status.is_tmg_stream_on = false;
			DP_STREAM_INFO("* DP video stream is off *\n", stream->id);
		}
	}

	display->status.is_lp_enabled = true;
	DP_INFO("DP low power mode is entered\n");
}

int dp_display_lp_exit(struct dp_display *display)
{
	struct dp_power *power = display->power;
	struct dp_link *link = display->link;
	int ret = 0, max_retry = 3, i = 0;

	/* power isn`t in low power mode */
	if (!display->status.is_lp_enabled) {
		DP_INFO("lp mode is already exited\n");
		return 0;
	}

	if (display->power->state == DP_POWER_STATE_OFF) {
		DP_INFO("dp power is off\n");
		return -EINVAL;
	}

	if (display->status.hpd == DP_HPD_EVENT_PLUG_OUT) {
		DP_INFO("dp is in plug-out state\n");
		return -EINVAL;
	}

	if (power->funcs->hardware_prepare(power))
		goto reconnect;

	/* if sink is failed to exit lp mode, reconnect */
	while (++i <= max_retry) {
		ret = drm_dp_dpcd_writeb(&display->aux->base, DP_SET_POWER, DP_SET_POWER_D0);
		if (ret == 1)
			break;
	}
	if (i == max_retry) {
		DP_INFO("failed to set sink power mode to P0\n");
		goto reconnect;
	}

	/* if link is ok */
	if (dp_link_check_link_status(link))
		goto exit;

	/* link is not ok, retraining */
	if (link->funcs->start_link_training(link))
		goto reconnect;

exit:
	display->status.is_lp_enabled = false;
	DP_INFO("DP low power mode is exited\n");
	return 0;

reconnect:
	/**
	 * usb possible event:
	 * 1. dp plug in
	 * 2. dp plug out
	 * 3. dp power on and plug in
	 * 4. dp plug out and power off
	 */
	DP_INFO("re-plug to restore connection status\n");
	dp_hpd_reconnect(display);
	return -EINVAL;
}

static irqreturn_t dptx_irq_handler(int irq, void *data)
{
	struct dp_display *display = data;
	struct dp_intr_ops *intr_item;
	unsigned long flags;

	spin_lock_irqsave(&display->lock, flags);
	list_for_each_entry(intr_item, &display->irq_list, list) {
		if (intr_item->is_triggered(intr_item->data)) {
			intr_item->handler(intr_item->data);
			intr_item->clear(intr_item->data);
		}
	}
	spin_unlock_irqrestore(&display->lock, flags);

	return IRQ_HANDLED;
}

/* dptx controller interrupt register */
static int dptx_intr_init(struct dp_display *display)
{
	int ret;

	ret = request_irq(display->parser->dptx_irq, &dptx_irq_handler,
			0, "dptx_irq", display);
	if (ret) {
		DP_ERROR("failed to request dptx irq, ret %d\n", ret);
		return ret;
	}

	return 0;
}

/* dptx controller interrupt unregister */
static void dptx_intr_deinit(struct dp_display *display)
{
	disable_irq(display->parser->dptx_irq);
	free_irq(display->parser->dptx_irq, display);
}

void dptx_irq_register(struct dp_display *display,
		struct dp_intr_ops *ops)
{
	unsigned long flags;
	struct dp_intr_ops *item;

	spin_lock_irqsave(&display->lock, flags);
	list_for_each_entry(item, &display->irq_list, list) {
		if (item == ops) {
			DP_INFO("ops is already registered\n");
			spin_unlock_irqrestore(&display->lock, flags);
			return;
		}
	}

	list_add_tail(&ops->list, &display->irq_list);
	spin_unlock_irqrestore(&display->lock, flags);
}

void dptx_irq_unregister(struct dp_display *display,
		struct dp_intr_ops *ops)
{
	unsigned long flags;

	spin_lock_irqsave(&display->lock, flags);
	list_del_init(&ops->list);
	spin_unlock_irqrestore(&display->lock, flags);
}

void dptx_irq_enable(struct dp_display *display, bool enable)
{
	struct dp_intr_ops *intr_item;
	unsigned long flags;

	spin_lock_irqsave(&display->lock, flags);
	list_for_each_entry(intr_item, &display->irq_list, list) {
		intr_item->enable(intr_item->data, enable);
	}
	spin_unlock_irqrestore(&display->lock, flags);
}

static int dp_display_hw_modules_init(struct platform_device *pdev,
		struct dp_display *display)
{
	struct dp_hw_modules *modules = &display->hw_modules;

	modules->hw_ctrl = dp_hw_ctrl_init(display->parser);
	if (IS_ERR_OR_NULL(modules->hw_ctrl)) {
		DP_ERROR("failed to init dp hw ctrl\n");
		goto err_hw_ctrl;
	}

	modules->hw_msgbus = dp_hw_msgbus_init(display->parser);
	if (IS_ERR_OR_NULL(modules->hw_msgbus)) {
		DP_ERROR("failed to init dp hw msgbus\n");
		goto err_hw_msgbus;
	}

	modules->hw_sctrl = dp_hw_sctrl_init(display->parser);
	if (IS_ERR_OR_NULL(modules->hw_sctrl)) {
		DP_ERROR("failed to init dp hw sctrl\n");
		goto err_hw_sctrl;
	}

	modules->hw_tmg = dp_hw_tmg_init(display->parser);
	if (IS_ERR_OR_NULL(modules->hw_tmg)) {
		DP_ERROR("failed to init dp hw tmg\n");
		goto err_hw_tmg;
	}

	modules->hw_hss1 = dp_hw_hss1_init(display->parser);
	if (IS_ERR_OR_NULL(modules->hw_hss1)) {
		DP_ERROR("failed to init dp hw hss1\n");
		goto err_hw_hss1;
	}

	return 0;

err_hw_hss1:
	dp_hw_tmg_deinit(modules->hw_tmg);
err_hw_tmg:
	dp_hw_sctrl_deinit(modules->hw_sctrl);
err_hw_sctrl:
	dp_hw_msgbus_deinit(modules->hw_msgbus);
err_hw_msgbus:
	dp_hw_ctrl_deinit(modules->hw_ctrl);
err_hw_ctrl:
	return -ENOMEM;
}

static void dp_display_hw_modules_deinit(struct dp_display *display)
{
	struct dp_hw_modules *modules = &display->hw_modules;

	dp_hw_hss1_deinit(modules->hw_hss1);
	dp_hw_tmg_deinit(modules->hw_tmg);
	dp_hw_sctrl_deinit(modules->hw_sctrl);
	dp_hw_msgbus_deinit(modules->hw_msgbus);
	dp_hw_ctrl_deinit(modules->hw_ctrl);
}

static int __stream_init(struct dp_display *display)
{
	int ret, i;

	for (i = 0; i < display->max_stream_count; i++) {
		ret = dp_display_stream_init(display, i);
		if (ret) {
			DP_ERROR("failed to init dp stream %d\n", i);
			int j;

			for (j = i - 1; j >= 0; j--)
				dp_display_stream_deinit(display, j);

			return ret;
		}
	}

	return 0;
}

static void __stream_deinit(struct dp_display *display)
{
	int i;

	for (i = display->max_stream_count - 1; i >= 0 ; i--)
		dp_display_stream_deinit(display, i);
}

static int dp_display_init(struct platform_device *pdev, struct dp_display *display)
{
	int ret;

	spin_lock_init(&display->lock);
	INIT_LIST_HEAD(&display->irq_list);
	display->pdev = pdev;

#if IS_ENABLED(CONFIG_XRING_MITEE_SUPPORT)
	ret = dp_hdcp_init(display, &display->hdcp);
	if (ret) {
		DP_ERROR("failed to init dp hdcp\n");
		goto err_hdcp;
	}
#endif

	ret = dp_parser_init(pdev, &display->parser);
	if (ret) {
		DP_ERROR("failed to init dp parser\n");
		goto err_parser;
	}
	display->max_stream_count = display->parser->max_stream_count;

	ret = dp_display_hw_modules_init(pdev, display);
	if (ret) {
		DP_ERROR("failed to init dp hw modules\n");
		goto err_hw_modules;
	}

	ret = dptx_intr_init(display);
	if (ret) {
		DP_ERROR("failed to register dp interrupt\n");
		goto err_intr;
	}

	ret = dp_aux_init(display, &display->aux);
	if (ret) {
		DP_ERROR("failed to register dp aux\n");
		goto err_aux;
	}

	ret = dp_hpd_init(display, &display->hpd);
	if (ret) {
		DP_ERROR("failed to register dp hpd\n");
		goto err_hpd;
	}

	ret = dp_power_init(display);
	if (ret) {
		DP_ERROR("failed to init dp power\n");
		goto err_power;
	}

	ret = dp_link_init(display, &display->link);
	if (ret) {
		DP_ERROR("failed to init dp link\n");
		goto err_link;
	}

	ret = __stream_init(display);
	if (ret) {
		DP_ERROR("failed to init dp streams\n");
		goto err_stream;
	}

	display->feature_ctrl.mst_enable = display->parser->mst_capable;
	display->feature_ctrl.dp_hdcp_enable = display->parser->hdcp_support;
	display->feature_ctrl.lp_enable = true;
	s_display = display;

	return 0;

err_stream:
	dp_link_deinit(display->link);
err_link:
	dp_power_deinit(display->power);
err_power:
	dp_hpd_deinit(display->hpd);
err_hpd:
	dp_aux_deinit(display->aux);
err_aux:
	dptx_intr_deinit(display);
err_intr:
	dp_display_hw_modules_deinit(display);
err_hw_modules:
	display->max_stream_count = 0;
	dp_parser_deinit(display->parser);
err_parser:
#if IS_ENABLED(CONFIG_XRING_MITEE_SUPPORT)
	dp_hdcp_deinit(display->hdcp);
err_hdcp:
#endif
	return ret;
}

static void dp_display_deinit(struct dp_display *display)
{
	s_display = NULL;
	__stream_deinit(display);
	dp_link_deinit(display->link);
	dp_power_deinit(display->power);
	dp_hpd_deinit(display->hpd);
	dp_aux_deinit(display->aux);
	dptx_intr_deinit(display);
	dp_display_hw_modules_deinit(display);
	dp_parser_deinit(display->parser);
#if IS_ENABLED(CONFIG_XRING_MITEE_SUPPORT)
	dp_hdcp_deinit(display->hdcp);
#endif
}

static struct xr_dp_ops gdp_ops = {
	.manage_power = dp_manage_power,
	.hpd_evt_notifier = dp_handle_hpd_event,
};

static int dp_display_usb_get(struct platform_device *pdev, struct dp_display *display)
{
	int ret = 0;

	display->xr_usb = xr_usb_port_of_get(pdev->dev.of_node);
	if (!display->xr_usb) {
		DP_INFO("cannot get xrusb, retry\n");
		return -EPROBE_DEFER;
	}

	ret = xr_usbdp_ops_register(display->xr_usb, &gdp_ops);
	if (ret) {
		DP_ERROR("register xr usb_dp ops failed\n");
		xr_usb_port_of_put(display->xr_usb);
		display->xr_usb = NULL;
		return -EINVAL;
	}

	return 0;
}

static void dp_display_usb_put(struct dp_display *display)
{
	xr_usbdp_ops_unregister(display->xr_usb);
	xr_usb_port_of_put(display->xr_usb);
	display->xr_usb = NULL;
}

static int dp_probe(struct platform_device *pdev)
{
	struct dp_display *display;
	int ret;

	DP_INFO("DP PROBE\n");

	display = kzalloc(sizeof(*display), GFP_KERNEL);
	if (!display)
		return -ENOMEM;

	ret = dp_display_init(pdev, display);
	if (ret) {
		DP_ERROR("failed to init dp display, ret %d\n", ret);
		goto err_disp_init;
	}

	ret = dp_display_usb_get(pdev, display);
	if (ret) {
		DP_ERROR("failed to get xr usb, ret %d\n", ret);
		goto err_usb;
	}

	/**
	 * platform_set_drvdata should be called before component_add.
	 * if dp driver is the last one of components which called component_add,
	 * component_add will call dp_component_ops.bind (dp_bind).
	 * dp_bind use platform_get_drvdata to get dp_display. if
	 * this line is set after dp_drm_init, dp_bind will get a NULL pointer.
	 */
	platform_set_drvdata(pdev, display);

	ret = dp_drm_init(pdev);
	if (ret) {
		DP_DEBUG("failed to init dp drm, ret %d\n", ret);
		goto err_drm_init;
	}

	return 0;

err_drm_init:
	platform_set_drvdata(pdev, NULL);
	dp_display_usb_put(display);
err_usb:
	dp_display_deinit(display);
err_disp_init:
	kfree(display);
	return ret;
}

static void __dp_remove(struct platform_device *pdev)
{
	struct dp_display *display;

	display = platform_get_drvdata(pdev);

	dp_drm_deinit(pdev);

	dp_display_usb_put(display);

	dp_display_deinit(display);

	platform_set_drvdata(pdev, NULL);

	kfree(display);
}

static void dp_remove(struct platform_device *pdev)
{
	__dp_remove(pdev);
}

static struct platform_driver dp_driver = {
	.probe = dp_probe,
	.remove = dp_remove,
	.driver = {
		.name = DP_DRV_NAME,
		.of_match_table = dp_of_match,
		.suppress_bind_attrs = true,
	},
};

int __init dp_drv_register(void)
{
	return platform_driver_register(&dp_driver);
}

void __exit dp_drv_unregister(void)
{
	platform_driver_unregister(&dp_driver);
}
