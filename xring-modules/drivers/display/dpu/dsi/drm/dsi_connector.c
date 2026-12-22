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

#include <drm/drm_atomic_helper.h>
#include <drm/drm_probe_helper.h>
#include <drm/drm_vblank.h>

#include "dsi_connector.h"
#include "dpu_crtc.h"
#include "dpu_kms.h"
#include "dpu_cmdlist_node.h"
#include "dpu_wfd.h"
#include "dpu_exception.h"
#include "dpu_idle_helper.h"
#include "dpu_hw_ulps.h"
#include "dsi_esd.h"
#include "dsi_panel.h"
#include <linux/version.h>

#define DEFAULT_MIN_BRIGHTNESS 20
#define DEFAULT_INIT_BRIGHTNESS 1023

void dsi_connector_at_once_update(struct dpu_kms_module_param *param)
{
	struct dsi_connector_state *dsi_state;
	struct dsi_connector *dsi_connector;
	struct drm_connector *drm_conn;
	struct dsi_display *display;

	if (unlikely(!param)) {
		DSI_ERROR("invalid parameter\n");
		return;
	}

	drm_conn = dsi_primary_connector_get(param->crtc->dev);
	if (!drm_conn)
		return;

	dsi_connector = to_dsi_connector(drm_conn);
	dsi_state = to_dsi_connector_state(dsi_connector->base.state);
	display = dsi_connector->display;
	if (dsi_state->need_at_once)
		display->tmg_cfg.at_once = true;

	dsi_display_at_once_update(display);

	dsi_state->need_at_once = false;
	display->tmg_cfg.at_once = false;
}

void dsi_cmdlist_cfg_rdy_clr_handler(struct dsi_connector *dsi_conn)
{
	if (!dsi_conn) {
		DSI_ERROR("dsi_connector is null\n");
		return;
	}

	atomic_set(&dsi_conn->cmdlist_cfg_done_flag, 1);
	wake_up(&dsi_conn->cmdlist_cfg_done_wq);
}

inline void dsi_connector_lock(struct dsi_connector *dsi_conn)
{
	static int count;

	DSI_DEBUG("request conn_lock %d\n", count);
	mutex_lock(&dsi_conn->conn_lock);
	count++;
}

inline void dsi_connector_unlock(struct dsi_connector *dsi_conn)
{
	static int count;

	DSI_DEBUG("release conn_lock %d\n", count);
	mutex_unlock(&dsi_conn->conn_lock);
	count++;
}

void dsi_connector_ctrl_mode_init(struct drm_connector *connector)
{
	struct dsi_connector *dsi_connector;
	int ret;

	dsi_connector = to_dsi_connector(connector);

	ret = dsi_display_ctrl_mode_init(dsi_connector->display);
	if (ret)
		DSI_ERROR("dsi ctrl enable failed\n");
}

static const struct drm_prop_enum_list dpu_power_mode[] = {
	{DPU_POWER_MODE_ON,            "ON"},
	{DPU_POWER_MODE_DOZE,          "DOZE"},
	{DPU_POWER_MODE_DOZE_SUSPEND,  "DOZE_SUSPEND"},
	{DPU_POWER_MODE_OFF,           "OFF"},
};

struct drm_connector *dsi_primary_connector_get(struct drm_device *drm_dev)
{
	struct drm_connector_list_iter list_iter;
	struct dsi_connector *dsi_connector;
	struct drm_connector *connector;
	enum dsi_display_type type;
	bool found = false;

	if (!drm_dev) {
		DSI_ERROR("invalid pramter\n");
		return ERR_PTR(-EINVAL);
	}

	drm_connector_list_iter_begin(drm_dev, &list_iter);
	drm_for_each_connector_iter(connector, &list_iter) {
		if (connector->connector_type == DRM_MODE_CONNECTOR_DSI) {
			dsi_connector = to_dsi_connector(connector);
			type = dsi_connector->display->display_type;
			if (type == DSI_DISPLAY_PRIMARY) {
				found = true;
				break;
			}
		}
	}
	drm_connector_list_iter_end(&list_iter);
	return found ? connector : NULL;
}

struct drm_connector *dsi_connector_get_for_type(struct drm_device *drm_dev, uint32_t type)
{
	struct drm_connector_list_iter list_iter;
	struct dsi_connector *dsi_connector;
	struct drm_connector *connector;
	bool found = false;

	if (!drm_dev) {
		DSI_ERROR("invalid pramter\n");
		return ERR_PTR(-EINVAL);
	}

	drm_connector_list_iter_begin(drm_dev, &list_iter);
	drm_for_each_connector_iter(connector, &list_iter) {
		if (connector->connector_type == DRM_MODE_CONNECTOR_DSI) {
			dsi_connector = to_dsi_connector(connector);
			if ((uint32_t)dsi_connector->display->display_type == type) {
				found = true;
				break;
			}
		}
	}
	drm_connector_list_iter_end(&list_iter);
	return found ? connector : NULL;
}

struct drm_connector *dsi_connector_get_from_crtc_state(struct drm_crtc_state *new_state)
{
	struct drm_connector *drm_conn;
	u32 mask;
	bool found = false;

	for_each_connector_per_crtc(drm_conn, new_state, mask) {
		if (drm_conn->connector_type == DRM_MODE_CONNECTOR_DSI) {
			found = true;
			break;
		}
	}
	return found ? drm_conn : NULL;
}

bool dsi_connector_is_cmd_mode(struct drm_connector *connector)
{
	struct dsi_connector *dsi_connector;
	enum dsi_ctrl_mode ctrl_mode;
	bool is_cmd_mode = true;
	int ret = 0;

	if (!connector)
		return is_cmd_mode;

	dsi_connector = to_dsi_connector(connector);
	ret = dsi_display_ctrl_mode_get(dsi_connector->display, &ctrl_mode);
	if (ret) {
		DSI_ERROR("failed to get dsi ctrl mode\n");
		return is_cmd_mode;
	}

	if (ctrl_mode == DSI_VIDEO_MODE)
		is_cmd_mode = false;

	return is_cmd_mode;
}

static int dsi_connector_set_roi_property(
		struct dsi_connector *dsi_connector,
		struct dsi_connector_state *dsi_state,
		void __user *user_ptr)
{
	struct drm_clip_rect roi_cfg;

	if (!dsi_connector || !dsi_state) {
		DSI_ERROR("invalid parameter\n");
		return -EINVAL;
	}

	if (!user_ptr) {
		DSI_ERROR("invalid user pointer, rois cleared\n");
		return 0;
	}

	if (copy_from_user(&roi_cfg, user_ptr, sizeof(roi_cfg))) {
		DSI_ERROR("failed to copy roi_cfg data from user\n");
		return -EFAULT;
	}

	memcpy(&dsi_state->roi_cfg, &roi_cfg, sizeof(roi_cfg));

	return 0;
}

static int dsi_connector_atomic_set_property(struct drm_connector *connector,
		struct drm_connector_state *state,
		struct drm_property *property,
		uint64_t val)
{
	struct dsi_connector_state *dsi_state;
	struct dsi_connector *dsi_connector;
	int ret = 0;

	if (!connector || !state || !property) {
		DSI_ERROR("invalid argument, conn %pK, state %pK, prop %pK\n",
				connector, state, property);
		return -EINVAL;
	}

	dsi_connector = to_dsi_connector(connector);
	dsi_state = to_dsi_connector_state(state);

	if (property == dsi_connector->roi_prop) {
		ret = dsi_connector_set_roi_property(dsi_connector, dsi_state,
				(void *)(uintptr_t)val);
		if (ret) {
			DSI_ERROR("failed to set dsi connector roi\n");
			return ret;
		}
	} else if (property == dsi_connector->power_mode_prop) {
		dsi_state->power_mode = val;
		dsi_state->pm_changed = true;
	} else if (property == dsi_connector->at_once_prop) {
		dsi_state->need_at_once = !!val;
		DSI_DEBUG("need_at_once: %d\n", dsi_state->need_at_once);
	} else {
		DSI_ERROR("unknow property %s: %lld\n", property->name, val);
		return -EINVAL;
	}

	DPU_PROPERTY_DEBUG("set property %s: %lld\n", property->name, val);

	return 0;
}

static int dsi_connector_atomic_get_property(struct drm_connector *connector,
		const struct drm_connector_state *state,
		struct drm_property *property,
		uint64_t *val)
{
	struct dsi_connector_state *dsi_state;
	struct dsi_connector *dsi_connector;
	struct dsi_panel_info *panel_info;
	struct dsi_display_info *info;
	struct dsi_display *display;
	u16 real_width;
	int ret = 0;

	if (!connector || !state) {
		DSI_ERROR("invalid argument, conn %pK, state %pK\n",
				connector, state);
		return -EINVAL;
	}

	dsi_connector = to_dsi_connector(connector);
	dsi_state = to_dsi_connector_state(state);
	display = dsi_connector->display;

	if (property == dsi_connector->roi_prop) {
		*val = 0;
	} else if (property == dsi_connector->panel_caps_prop) {
		*val = dsi_connector->panel_caps_blob->base.id;
	} else if (property == dsi_connector->pu_align_size_prop) {
		panel_info = &display->panel->panel_info;
		info = &display->display_info;
		real_width = info->hdisplay << (info->is_dual_port ? 1 : 0);
		if (!panel_info->partial_update_enable) {
			*val = info->vdisplay;
			*val = (*val << 32) | real_width;
		} else if (info->dsc_en) {
			*val = display->panel->panel_info.host_info.dsc_parms.slice_height;
			*val = (*val << 32) | real_width;
		} else {
			*val = 0;
		}
	} else if (property == dsi_connector->power_mode_prop) {
		*val = 0;
	} else if (property == dsi_connector->at_once_prop) {
		*val = dsi_state->need_at_once;
	} else if (property == dsi_connector->sel_mixer_id_prop) {
		*val = display->sel_mixer_id;
	} else {
		DSI_ERROR("failed to get property: %s", property->name);
		ret = -EINVAL;
		goto error;
	}

	DPU_PROPERTY_DEBUG("get property %s: %lld\n", property->name, *val);

error:
	return ret;
}

static int dsi_connector_get_modes(struct drm_connector *connector)
{
	struct dsi_connector *dsi_connector;
	struct dsi_panel_info *panel_info;
	struct edid edid = {0};
	int mode_count = 0;
	int ret = 0;

	if (!connector) {
		DSI_ERROR("invalid parameters, %pK\n", connector);
		return 0;
	}

	dsi_connector = to_dsi_connector(connector);

	mode_count = dsi_display_modes_get(connector, dsi_connector->display);
	if (!mode_count) {
		DSI_ERROR("failed to get modes\n");
		return 0;
	}

	panel_info = &dsi_connector->display->panel->panel_info;
	dsi_panel_edid_get(dsi_connector->display->panel, &edid);
	ret = drm_connector_update_edid_property(connector, &edid);
	if (ret) {
		mode_count = 0;
		DSI_ERROR("failed to update edid property\n");
	}

	/* display_info will be updated in drm_connector_update_edid_property */
	connector->display_info.width_mm = panel_info->physical_info.width_mm;
	connector->display_info.height_mm = panel_info->physical_info.height_mm;

	DSI_DEBUG("get %d modes\n", mode_count);

	return mode_count;
}

static int dsi_connector_detect_ctx(struct drm_connector *connector,
	struct drm_modeset_acquire_ctx *ctx, bool force)
{
	struct dsi_connector *dsi_connector;
	struct dsi_display *display;

	if (!connector || !ctx) {
		DSI_ERROR("invalid parameters, %pK, %pK\n", connector, ctx);
		return -EINVAL;
	}

	dsi_connector = to_dsi_connector(connector);
	display = dsi_connector->display;

	connector->display_info.width_mm = display->display_info.width_mm;
	connector->display_info.height_mm = display->display_info.height_mm;
	DSI_DEBUG("connector id: %d, connection status: %d\n",
			connector->base.id, dsi_connector->status);

	return (int)dsi_connector->status;
}

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
static enum drm_mode_status dsi_connector_mode_valid(
		struct drm_connector *connector,
		struct drm_display_mode *mode)
#else
static enum drm_mode_status dsi_connector_mode_valid(
		struct drm_connector *connector,
		const struct drm_display_mode *mode)
#endif
{
	struct dsi_connector *dsi_connector;

	if (!connector || !mode) {
		DSI_ERROR("invalid parameters, %pK, %pK\n", connector, mode);
		return MODE_ERROR;
	}

	dsi_connector = to_dsi_connector(connector);

	if (dsi_display_mode_validate(dsi_connector->display, mode))
		return MODE_BAD;

	return MODE_OK;
}

static int dsi_connector_power_mode_check(struct drm_connector *connector,
		struct drm_atomic_state *state)
{
	struct dsi_connector_state *dsi_connector_state;
	struct dsi_connector *dsi_connector;
	struct drm_connector_state *new_state;
	u32 current_power_mode;
	u32 new_power_mode;
	bool support_aod;

	new_state = drm_atomic_get_new_connector_state(state, connector);
	dsi_connector_state = to_dsi_connector_state(new_state);

	if (dsi_connector_state->pm_changed == false)
		return 0;

	new_power_mode = dsi_connector_state->power_mode;
	dsi_connector = to_dsi_connector(connector);
	current_power_mode = dsi_connector->current_power_mode;

	if (new_power_mode > DPU_POWER_MODE_OFF) {
		DSI_ERROR("invalid power mode: %u\n", new_power_mode);
		return -EINVAL;
	}

	support_aod = dsi_connector->display->panel->panel_info.support_aod;
	if ((!support_aod) && (new_power_mode == DPU_POWER_MODE_DOZE ||
			new_power_mode == DPU_POWER_MODE_DOZE_SUSPEND)) {
		DSI_ERROR("dsi not support power mode (%s), because not support aod\n",
				get_dpu_power_mode_name(new_power_mode));
		return -EINVAL;
	}

	if ((current_power_mode == DPU_POWER_MODE_OFF || current_power_mode == DPU_POWER_MODE_ON) &&
			(new_power_mode == DPU_POWER_MODE_DOZE_SUSPEND)) {
		DSI_ERROR("dsi not support transition power mode from (%s) to (%s)\n",
				get_dpu_power_mode_name(current_power_mode),
				get_dpu_power_mode_name(new_power_mode));
		return -EINVAL;
	}

	return 0;
}

static int dsi_connector_atomic_check(struct drm_connector *connector,
		struct drm_atomic_state *state)
{
	int ret;

	if (!connector || !state) {
		DSI_ERROR("invalid parameters, %pK, %pK\n", connector, state);
		return -EINVAL;
	}

	ret = dsi_connector_power_mode_check(connector, state);
	if (ret) {
		DPU_ERROR("failed to dsi power mode check: %d\n", ret);
		return ret;
	}

	return 0;
}

static const struct drm_connector_helper_funcs dsi_connector_helper_ops = {
	.get_modes = dsi_connector_get_modes,
	.detect_ctx = dsi_connector_detect_ctx,
	.mode_valid = dsi_connector_mode_valid,
	.atomic_check = dsi_connector_atomic_check,
};

void dsi_connector_destroy(struct drm_connector *connector)
{
	struct dsi_connector *dsi_connector;

	if (!connector) {
		DSI_ERROR("invalid parameters, %pK\n", connector);
		return;
	}

	dsi_connector = to_dsi_connector(connector);

	drm_connector_unregister(connector);
	drm_connector_cleanup(connector);

	kfree(dsi_connector);
}

static int dsi_connector_fill_modes(struct drm_connector *connector,
		uint32_t max_width, uint32_t max_height)
{
	int mode_count;

	if (!connector) {
		DSI_ERROR("invalid parameter\n");
		return 0;
	}

	mode_count = drm_helper_probe_single_connector_modes(connector,
			max_width, max_height);

	DSI_DEBUG("success probe %d modes\n", mode_count);

	return mode_count;
}

static struct drm_connector_state *dsi_connector_atomic_duplicate_state(
		struct drm_connector *connector)
{
	struct dsi_connector_state *dsi_conn_state, *dsi_old_conn_state;

	if (!connector) {
		DSI_ERROR("invalid parameters\n");
		return NULL;
	}

	dsi_old_conn_state = to_dsi_connector_state(connector->state);

	dsi_conn_state = kzalloc(sizeof(*dsi_conn_state),
			GFP_KERNEL);
	if (!dsi_conn_state)
		return NULL;

	memcpy(&dsi_conn_state->roi_cfg, &dsi_old_conn_state->roi_cfg,
			sizeof(dsi_conn_state->roi_cfg));

	__drm_atomic_helper_connector_duplicate_state(connector,
			&dsi_conn_state->base);

	return &dsi_conn_state->base;
}

static void dsi_connector_atomic_destroy_state(
		struct drm_connector *connector,
		struct drm_connector_state *state)
{
	struct dsi_connector_state *dsi_conn_state;

	if (!connector || !state) {
		DSI_ERROR("invalid parameters, %pK, %pK\n",
				connector, state);
		return;
	}

	dsi_conn_state = to_dsi_connector_state(state);

	if (is_cmdlist_node(dsi_conn_state->node_id) &&
			is_cmdlist_node_unused(dsi_conn_state->node_id))
		cmdlist_node_delete(dsi_conn_state->node_id);

	__drm_atomic_helper_connector_destroy_state(
			&dsi_conn_state->base);

	kfree(dsi_conn_state);
}

static void dsi_connector_reset(struct drm_connector *connector)
{
	struct dsi_connector_state *dsi_conn_state;

	if (!connector) {
		DSI_ERROR("invalid parameters, %pK\n", connector);
		return;
	}

	if (connector->state) {
		dsi_connector_atomic_destroy_state(connector, connector->state);
		connector->state = NULL;
	}

	dsi_conn_state = kzalloc(sizeof(*dsi_conn_state),
			GFP_KERNEL);
	if (!dsi_conn_state)
		return;

	dsi_conn_state->power_mode = DPU_POWER_MODE_OFF;
	dsi_conn_state->pm_changed = false;
	dsi_conn_state->need_at_once = false;

	__drm_atomic_helper_connector_reset(connector,
			&dsi_conn_state->base);
}

static const struct drm_connector_funcs dsi_connector_ops = {
	.reset = dsi_connector_reset,
	.destroy = dsi_connector_destroy,
	.fill_modes = dsi_connector_fill_modes,
	.atomic_duplicate_state = dsi_connector_atomic_duplicate_state,
	.atomic_destroy_state = dsi_connector_atomic_destroy_state,
	.atomic_set_property = dsi_connector_atomic_set_property,
	.atomic_get_property = dsi_connector_atomic_get_property,
};

static struct drm_property *dsi_connector_create_range_property(
		struct drm_connector *connector,
		char *name, uint64_t min, uint64_t max)
{
	struct drm_property *property;

	property = drm_property_create_range(connector->dev, 0,
			name, min, max);
	if (!property) {
		DSI_ERROR("drm_property_create_range fail: %s\n", name);
		return NULL;
	}

	drm_object_attach_property(&connector->base, property, 0);

	return property;
}

static int dsi_connector_create_blob_property(struct drm_connector *connector,
		struct drm_property **property, struct drm_property_blob **blob,
		const char *name, size_t blob_size)
{
	struct dsi_connector *dsi_connector;

	if (!connector || !property || !blob || !name) {
		DSI_ERROR("get invalid parameters, %pK, %pK, %pK, %s\n",
				connector, property, blob, name);
		return -EINVAL;
	}

	dsi_connector = to_dsi_connector(connector);
	*blob = drm_property_create_blob(connector->dev, blob_size, NULL);
	if (!(*blob)) {
		DSI_ERROR("failed to create blob: %s\n", name);
		return -ENOMEM;
	}

	*property = drm_property_create(connector->dev,
			DRM_MODE_PROP_BLOB, name, 0);
	if (!(*property)) {
		DSI_ERROR("drm_property_create %s failed", name);
		return -ENOMEM;
	}

	drm_object_attach_property(&connector->base, *property,
			(*blob)->base.id);

	DSI_DEBUG("create blob %s, size %lu\n", name, blob_size);
	return 0;
}

static struct drm_property *dsi_connector_create_enum_property(
		struct drm_connector *connector, char *name,
		const struct drm_prop_enum_list *props, int num_values)
{
	struct drm_property *prop;

	prop = drm_property_create_enum(connector->dev, 0,
			name, props, num_values);
	if (!prop)
		return NULL;

	drm_object_attach_property(&connector->base, prop, 0);
	return prop;
}

static int dsi_connector_create_properties(struct drm_connector *connector)
{
	struct dsi_connector *dsi_connector;
	struct dsi_display *display;
	int ret = 0;

	if (!connector) {
		DSI_ERROR("invalid connector %pK\n", connector);
		return -EINVAL;
	}

	dsi_connector = to_dsi_connector(connector);
	display = dsi_connector->display;

	/* create roi property */
	dsi_connector->roi_prop = dsi_connector_create_range_property(connector,
			"roi", 0, ~0);
	if (IS_ERR_OR_NULL(dsi_connector->roi_prop)) {
		DSI_ERROR("failed to create roi property\n");
		return -ENOMEM;
	}

	ret = dsi_connector_create_blob_property(connector,
			&dsi_connector->panel_caps_prop,
			&dsi_connector->panel_caps_blob,
			"PANEL_CAPS",
			sizeof(struct dsi_panel_caps));

	dsi_connector->pu_align_size_prop = dsi_connector_create_range_property(connector,
			"pu_align_size", 0, U64_MAX);
	if (!dsi_connector->pu_align_size_prop)
		return -ENOMEM;

	dsi_connector->sel_mixer_id_prop = dsi_connector_create_range_property(connector,
			"sel_mixer_id", 0, MIXER_MAX);
	if (IS_ERR_OR_NULL(dsi_connector->sel_mixer_id_prop)) {
		DSI_ERROR("failed to create sel_mixer_id_prop\n");
		return -ENOMEM;
	}

	dsi_connector->power_mode_prop = dsi_connector_create_enum_property(
			connector, "power_mode", dpu_power_mode,
			ARRAY_SIZE(dpu_power_mode));
	if (IS_ERR_OR_NULL(dsi_connector->power_mode_prop)) {
		DSI_ERROR("failed to create low power property\n");
		return -ENOMEM;
	}

	dsi_connector->at_once_prop = dsi_connector_create_range_property(connector,
			"at_once", 0, U64_MAX);
	if (!dsi_connector->at_once_prop)
		return -ENOMEM;

	return ret;
}

static int dsi_connector_update_panel_caps_property(struct drm_connector *connector)
{
	struct dsi_connector *dsi_connector = to_dsi_connector(connector);
	struct dsi_display *display = dsi_connector->display;
	struct drm_display_mode drm_mode;
	struct dsi_panel_hdr_caps *hdr_caps;
	struct dsi_panel_info *panel_info;
	struct dsi_panel_caps panel_caps;
	size_t panel_name_len;
	int i;

	panel_info = &display->panel->panel_info;
	hdr_caps = &display->panel->panel_info.hdr_info;
	memset(&panel_caps, 0, sizeof(panel_caps));
	if (hdr_caps->hdr_enabled) {
		memcpy(&panel_caps.hdr_caps, (void *)hdr_caps,
				sizeof(panel_caps.hdr_caps));
		DSI_DEBUG("hdr_caps: %d, %d, name: %s\n",
				panel_caps.hdr_caps.blackness_level,
				panel_caps.hdr_caps.peak_brightness,
				panel_info->name);
	}

	panel_name_len = strlen(panel_info->name);
	if (!panel_name_len || panel_name_len >= MAX_DSI_PANEL_NAME_LENGTH)
		DSI_WARN("invalid panel name length %zu\n", panel_name_len);
	else
		strcpy(panel_caps.name, panel_info->name);

	panel_caps.min_brightness = DEFAULT_MIN_BRIGHTNESS;

	for (i = 0; i < panel_info->num_modes; i++) {
		panel_caps.vrr_caps[i].frame_rate =
				panel_info->modes[i].timing.framerate;
		panel_caps.vrr_caps[i].h_skew =
				panel_info->modes[i].timing.h_skew;
		panel_caps.vrr_caps[i].te_rate = panel_info->modes[i].timing.te_rate;
		panel_caps.vrr_caps[i].vrr_type = panel_info->modes[i].vrr_type;
		panel_caps.vrr_caps[i].base_rate = panel_info->modes[i].timing.base_rate;
		panel_caps.vrr_caps[i].avr_step_rate = panel_info->modes[i].timing.avr_step_rate;
		DSI_DEBUG("get vrr caps %d, %d, %d, %d, %d, %d\n",
				panel_caps.vrr_caps[i].frame_rate,
				panel_caps.vrr_caps[i].h_skew,
				panel_caps.vrr_caps[i].te_rate,
				panel_caps.vrr_caps[i].base_rate,
				panel_caps.vrr_caps[i].vrr_type,
				panel_caps.vrr_caps[i].avr_step_rate);
	}
	panel_caps.num_modes = panel_info->num_modes;

	/* Todo: support video aod */
	if (panel_info->support_aod)
		panel_caps.aod_mode = AOD_MODE_DOZE_MASK | AOD_MODE_SUSPEND_MASK;

	panel_caps.init_brightness = DEFAULT_INIT_BRIGHTNESS;
	DSI_DEBUG("set get uefi brightness %d\n", panel_caps.init_brightness);

	if (panel_info->num_modes) {
		dsi_panel_get_drm_mode(display->panel, 0, &drm_mode);
		panel_caps.is_pad = (drm_mode.hdisplay > drm_mode.vdisplay) ? true : false;
	}
	panel_caps.is_video = dsi_connector_is_cmd_mode(connector) ? false : true;
	panel_caps.is_source_split = panel_info->is_source_split;

	memcpy(dsi_connector->panel_caps_blob->data, (void *)&panel_caps,
				dsi_connector->panel_caps_blob->length);
	return 0;
}

struct drm_connector *dsi_connector_create(struct drm_device *drm_dev,
		struct drm_encoder *drm_encoder, struct dsi_display *display)
{
	struct dsi_connector *dsi_connector;
	int ret = 0;

	dsi_connector = kzalloc(sizeof(*dsi_connector), GFP_KERNEL);
	if (!dsi_connector)
		return ERR_PTR(-ENOMEM);

	ret = drm_connector_init(drm_dev, &dsi_connector->base,
			&dsi_connector_ops,
			DRM_MODE_CONNECTOR_DSI);
	if (ret) {
		DSI_ERROR("failed to init dsi drm connector\n");
		goto error;
	}

	drm_connector_helper_add(&dsi_connector->base,
			&dsi_connector_helper_ops);

	dsi_connector->encoder = drm_encoder;
	dsi_connector->display = display;
	dsi_connector->drm_dev = drm_dev;
	dsi_connector->current_power_mode = DPU_POWER_MODE_OFF;
	dsi_connector->sw_clr_fail_cnt = 0;
	dsi_connector->continous_succ_cnt = 0;
	dsi_connector->power_count = 0;
	dsi_connector->status = connector_status_connected;

	atomic_set(&dsi_connector->cmdlist_cfg_done_flag, 0);
	init_waitqueue_head(&dsi_connector->cmdlist_cfg_done_wq);
	dpu_hw_ulps_init(&dsi_connector->hw_ulps);

	/* TODO: add dsi connector property init in here */
	ret = dsi_connector_create_properties(&dsi_connector->base);
	if (ret) {
		DSI_ERROR("failed to create connector properties\n");
		goto attach_fail;
	}

	dsi_connector_update_panel_caps_property(&dsi_connector->base);

	mutex_init(&dsi_connector->conn_lock);

	return &dsi_connector->base;

attach_fail:
	drm_connector_cleanup(&dsi_connector->base);
error:
	kfree(dsi_connector);
	return ERR_PTR(ret);
}

int dsi_connector_pu_area_update(struct dsi_connector *connector, struct drm_atomic_state *state)
{
	struct dpu_crtc_state *dpu_cstate;
	struct dpu_pu_cfg *cfg;
	struct dsi_display *display;

	if (!connector) {
		DSI_ERROR("nullptr!\n");
		return -EINVAL;
	}

	display = connector->display;
	dpu_cstate = to_dpu_crtc_state(connector->base.state->crtc->state);
	cfg = &dpu_cstate->pu_cfg;

	display->tmg_cfg.partial.xs = 0;
	display->tmg_cfg.partial.ys = cfg->panel_y;
	display->tmg_cfg.partial.width = display->display_info.hdisplay;
	display->tmg_cfg.partial.height = cfg->height;
	DPU_DEBUG("pu area: %d %d\n", cfg->panel_y, cfg->height);

	if (cfg->height < display->display_info.vdisplay)
		display->tmg_cfg.partial_en = 1;
	else
		display->tmg_cfg.partial_en = 0;

	dsi_display_pu_area_update(display);

	return 0;
}

void dsi_connector_finish(struct dpu_kms_module_param *param)
{
	struct dsi_connector_state *dsi_conn_state;
	struct dsi_connector *dsi_connector;
	struct drm_connector *drm_conn;
	struct dsi_display *display;
	u32 mask;
	int ret;

	for_each_connector_per_crtc(drm_conn, param->new_state, mask) {
		if (drm_conn->connector_type == DRM_MODE_CONNECTOR_DSI) {
			dsi_connector = to_dsi_connector(drm_conn);
			dsi_conn_state = to_dsi_connector_state(drm_conn->state);
			display = dsi_connector->display;

			ret = dsi_display_finish(display);
			if (unlikely(ret))
				DSI_ERROR("failed to finish dsi display\n");
		}
	}
}

void dsi_cont_display_res_force_release(struct drm_device *drm_dev)
{
	struct drm_connector *drm_conn;
	struct dsi_connector *dsi_conn;
	struct dsi_display *display;
	int i;

	if (unlikely(!drm_dev)) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	for_each_dsi_connector(drm_conn, drm_dev, DSI_DISPLAY_MAX, i) {
		dsi_conn = to_dsi_connector(drm_conn);
		display = dsi_conn->display;
		dsi_esd_ctrl(display, false);
		display->panel->initialized = false;
	}
	DSI_INFO("force release dsi res for lastclose\n");
}
