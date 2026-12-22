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

#ifndef _DP_DISPLAY_H_
#define _DP_DISPLAY_H_

#include <linux/clk.h>
#include <drm/drm_device.h>
#include <drm/drm_connector.h>
#include <soc/xring/xr_usbdp_event.h>
#include "dp_hw_ctrl.h"
#include "dp_hw_msgbus.h"
#include "dp_hw_sctrl.h"
#include "dp_hw_tmg.h"
#include "dp_parser.h"
#include "dp_aux.h"
#include "dp_hpd.h"
#include "dp_panel.h"
#include "dp_power.h"
#include "dp_hdcp.h"
#include "dp_connector.h"

#define for_each_connected_dp_connector(display, dp_conn, i) \
	for (i = 0; i < display->max_stream_count && \
			(dp_conn = to_dp_connector(display->connectors[i])) && \
			dp_conn->is_connected; i++)

#define for_each_dp_connector(display, dp_conn, i) \
	for (i = 0; i < display->max_stream_count && (dp_conn = to_dp_connector(display->connectors[i])); i++)

/**
 * dp_intr_ops - dp internal interrupt structure
 * @data: private data pointer
 * @enable: enable callback pointer
 * @is_triggered: is triggered callback pointer
 * @clear: clear callback pointer
 * @handler: handler callback pointer
 * @list: operations list
 */
struct dp_intr_ops {
	void *data;
	int (*enable)(void *data, bool enable);
	bool (*is_triggered)(void *data);
	int (*clear)(void *data);
	int (*handler)(void *data);
	struct list_head list;
};

struct dp_hw_modules {
	struct dp_hw_ctrl *hw_ctrl;
	struct dp_hw_msgbus *hw_msgbus;
	struct dp_hw_sctrl *hw_sctrl;
	struct dp_hw_tmg *hw_tmg;
	struct dp_hw_hss1 *hw_hss1;
};

struct dp_display_feature_ctrl {
	bool dp_hdcp_enable;
	bool mst_enable;
	bool lp_enable;
};

struct dp_display_status {
	/* cable plugged info */
	enum dp_orientation orientation;
	enum dp_combo_mode combo_mode;
	u8 hpd;
	bool is_training_done;

	/* flag of hdcp enabled state */
	bool hdcp_availabled;
	/* flag of hdcp encryption enabled state */
	bool is_hdcp_encryption_enabled;
	bool is_lp_enabled;

	/* mst status */
	bool is_mst_enabled;
};

struct dp_display {
	struct drm_device *drm_dev;
	struct platform_device *pdev;

	/* video stream pipeline */
	u8 max_stream_count;
	struct dp_display_stream *streams[DP_MAX_STREAM_COUNT];
	struct drm_connector *connectors[DP_MAX_STREAM_COUNT];

	/* common internal modules */
	struct dp_mst *mst;
	struct dp_parser *parser;
	struct dp_aux *aux;
	struct dp_hpd *hpd;
	struct dp_link *link;
	struct dp_power *power;
	struct dp_hdcp *hdcp;
	struct dp_hw_modules hw_modules;

	/* external modules */
	struct xring_usb *xr_usb;

	struct dp_audio_cb *audio_cb;
	void *audio_priv_data;

	struct dp_display_feature_ctrl feature_ctrl;
	struct dp_display_status status;

	/* spinlock for dp interrupt */
	spinlock_t lock;
	struct list_head irq_list;
};

/**
 * dp_display_get - get dp display pointer
 * @index: the index of dp display
 *
 * Return: valid pointer on success, NULL on failure
 */
struct dp_display *dp_display_get(void);

void dp_display_stream_lock_get(struct dp_display *display);

void dp_display_stream_lock_put(struct dp_display *display);

/**
 * dptx_irq_enable - enable dp internal interrupt
 * @display: the pointer of dp display
 * @enable: enable or disable flag
 */
void dptx_irq_enable(struct dp_display *display, bool enable);

/**
 * dptx_irq_register - register dp internal interrupt
 * @display: the pointer of dp display
 * @ops: the operations of interrupt
 */
void dptx_irq_register(struct dp_display *display, struct dp_intr_ops *ops);

/**
 * dptx_irq_unregister - unregister dp internal interrupt
 * @display: the pointer of dp display
 * @ops: the operations of interrupt
 */
void dptx_irq_unregister(struct dp_display *display, struct dp_intr_ops *ops);

/**
 * dp_display_prepare_link_param - prepare link parameters
 * link parameters come from: a) device-tree pre-defined
 * b) sink capabilities  c) debugfs input
 * The function choose which parameters are used finally
 */
void dp_display_prepare_link_param(struct dp_display *display);

void dp_display_try_lp_enter(struct dp_display *display);

int dp_display_lp_exit(struct dp_display *display);

/* power on/off dptx hardware module */
int dp_manage_power(bool power_on, enum dp_orientation orientation, unsigned int usb_combo_mode);

#endif /* _DP_DISPLAY_H_ */
