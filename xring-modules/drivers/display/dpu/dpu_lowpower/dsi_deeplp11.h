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

#ifndef DSI_DEEPLP11_H
#define DSI_DEEPLP11_H

struct drm_crtc_state;
struct dsi_connector;
struct dsi_panel_mode;

enum deeplp11_trigger {
	DEEPLP11_TRIGGER_DSI_ENCODER,
	DEEPLP11_TRIGGER_VRR,
	DEEPLP11_TRIGGER_CMD,
	DEEPLP11_TRIGGER_IDLE,
	DEEPLP11_TRIGGER_DEBUGFS,
};

static const char * const deeplp11_trigger_str[] = {
	"dsi_encoder",
	"vrr",
	"cmd",
	"idle",
	"debugfs"
};

#if defined(CONFIG_XRING_DPU_DSI_DEEPLP11)

/**
 * dsi_deeplp11_enable - re-enable deep lp11 on idle exit
 *
 * @connector: the dsi connector phandle
 * @frame_no: current crtc frame number
 */
int dsi_deeplp11_enable(struct dsi_encoder *dsi_encoder, enum deeplp11_trigger trigger);

/**
 * dsi_deeplp11_disable - disable deep lp11 on idle enter
 *
 * @connector: the dsi connector phandle
 * @frame_no: current crtc frame number
 */
int dsi_deeplp11_disable(struct dsi_encoder *dsi_encoder, enum deeplp11_trigger trigger);

/**
 * dsi_deeplp11_status_dump - dump deep lp11 status
 *
 * @new_state: new crtc state
 */
void dsi_deeplp11_status_dump(struct drm_crtc_state *new_state);

/**
 * dsi_deeplp11_update - dynamic update deep lp11 state based on frame rate
 *
 * @connector: the dsi connector phandle
 * @mode: the current panel mode with framerate info
 * @frame_no: current crtc frame number
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_deeplp11_update(struct dsi_encoder *dsi_encoder, struct dsi_panel_mode *mode);


int dsi_deeplp11_debugfs_create(struct dsi_display *display, struct dentry *root);

int dsi_deeplp11_alloc(struct dsi_display *display);

void dsi_deeplp11_free(struct dsi_display *display);

int dsi_deeplp11_init(struct dsi_encoder *dsi_encoder, enum deeplp11_trigger trigger);

int dsi_deeplp11_deinit(struct dsi_encoder *dsi_encoder, enum deeplp11_trigger trigger);

#else /* not defined CONFIG_XRING_DPU_DSI_DEEPLP11 */

static inline int dsi_deeplp11_enable(struct dsi_encoder *dsi_encoder, enum deeplp11_trigger trigger)
{
	return 0;
}

static inline int dsi_deeplp11_disable(struct dsi_encoder *dsi_encoder, enum deeplp11_trigger trigger)
{
	return 0;
}

static inline int dsi_deeplp11_update(struct dsi_encoder *dsi_encoder, struct dsi_panel_mode *mode)
{
	return 0;
}

static inline int dsi_deeplp11_debugfs_create(struct dsi_display *display, struct dentry *root)
{
	return 0;
}

static inline int dsi_deeplp11_alloc(struct dsi_display *display)
{
	return 0;
}

static inline void dsi_deeplp11_free(struct dsi_display *display)
{

}

static inline int dsi_deeplp11_init(struct dsi_encoder *dsi_encoder, enum deeplp11_trigger trigger)
{
	return 0;
}

static inline int dsi_deeplp11_deinit(struct dsi_encoder *dsi_encoder, enum deeplp11_trigger trigger)
{
	return 0;
}

static inline void dsi_deeplp11_status_dump(struct drm_crtc_state *new_state)
{

}

#endif /* CONFIG_XRING_DPU_DSI_DEEPLP11 */

#endif
