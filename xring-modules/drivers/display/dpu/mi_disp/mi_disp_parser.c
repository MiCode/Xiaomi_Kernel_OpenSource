// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2023, The Linux Foundation. All rights reserved.
 * Copyright (c) 2023 XiaoMi, Inc. All rights reserved.
 */
#define pr_fmt(fmt)	"mi-disp-parse:[%s:%d] " fmt, __func__, __LINE__
#include <linux/delay.h>
#include <linux/slab.h>
#include <linux/gpio.h>
#include <linux/of_gpio.h>

#include "mi_disp_print.h"
#include "dsi_panel.h"
#include "mi_panel_id.h"
#include "mi_disp_parser.h"

#define SMEM_SW_DISPLAY_GAMMA_TABLE 499
#define DEFAULT_MAX_BRIGHTNESS_CLONE ((1 << 14) - 1)

int mi_dsi_panel_parse_esd_gpio_config(struct dsi_panel *panel)
{
	int rc = 0;
	struct device_node *np;
	struct mi_dsi_panel_cfg *mi_cfg = &panel->mi_panel.mi_cfg;

	np = panel->mipi_device.dev.of_node;
	mi_cfg->esd_err_irq_gpio = of_get_named_gpio(
			np, "mi,esd-err-irq-gpio", 0);
	if (gpio_is_valid(mi_cfg->esd_err_irq_gpio)) {
		mi_cfg->esd_err_irq = gpio_to_irq(mi_cfg->esd_err_irq_gpio);
		rc = gpio_request(mi_cfg->esd_err_irq_gpio, "esd_err_irq_gpio");
		if (rc)
			DISP_ERROR("Failed to request esd irq gpio %d, rc=%d\n",
				mi_cfg->esd_err_irq_gpio, rc);
		else
			gpio_direction_input(mi_cfg->esd_err_irq_gpio);
	}

	rc = of_property_read_u32(np, "mi,esd-err-irq-gpio-flag", &mi_cfg->esd_err_irq_flags);
	if (mi_cfg->esd_err_irq_flags)
		DISP_INFO("mi,esd-err-irq-gpio-flag is defined\n");

	return rc;
}

static void mi_dsi_panel_parse_round_corner_config(struct dsi_panel *panel)
{
	int rc = 0;
	struct device_node *np;
	struct mi_dsi_panel_cfg *mi_cfg = &panel->mi_panel.mi_cfg;

	np = panel->mipi_device.dev.of_node;
	mi_cfg->ddic_round_corner_enabled =
			of_property_read_bool(np, "mi,ddic-round-corner-enabled");
	if (mi_cfg->ddic_round_corner_enabled) {
		DISP_DEBUG("mi,ddic-round-corner-enabled is defined\n");
		rc = of_property_read_u32(np, "mi,ddic-round-corner-port-mode",
				&mi_cfg->ddic_round_corner_port_mode);
		DISP_INFO("mi,ddic-round-corner-mode is %d port mode\n",
				mi_cfg->ddic_round_corner_port_mode);
	}
}

static void mi_dsi_panel_parse_flat_config(struct dsi_panel *panel)
{
	struct device_node *np;
	struct mi_dsi_panel_cfg *mi_cfg = &panel->mi_panel.mi_cfg;

	np = panel->mipi_device.dev.of_node;
	mi_cfg->flat_sync_te = of_property_read_bool(np, "mi,flat-need-sync-te");
	if (mi_cfg->flat_sync_te)
		DISP_INFO("mi,flat-need-sync-te is defined\n");
	else
		DISP_DEBUG("mi,flat-need-sync-te is undefined\n");
	mi_cfg->flatmode_default_on_enabled = of_property_read_bool(np,
				"mi,flatmode-default-on-enabled");
	if (mi_cfg->flatmode_default_on_enabled)
		DISP_INFO("flat mode is  default enabled\n");

	mi_cfg->flat_update_flag = of_property_read_bool(np, "mi,flat-update-flag");
	if (mi_cfg->flat_update_flag)
		DISP_INFO("mi,flat-update-flag is defined\n");
	else
		DISP_DEBUG("mi,flat-update-flag is undefined\n");
}

static int mi_dsi_panel_parse_dc_config(struct dsi_panel *panel)
{
	int rc = 0;
	struct device_node *np;
	struct mi_dsi_panel_cfg *mi_cfg = &panel->mi_panel.mi_cfg;
	const char *string;

	np = panel->mipi_device.dev.of_node;
	rc = of_property_read_u32(np, "mi,dsi-panel-low-dbv-dc-off-threshold",
		&mi_cfg->low_dbv_dc_off_threshold);
	if (rc)
		mi_cfg->low_dbv_dc_off_threshold = 0;
	if (of_property_read_u32(np,
			"mi,pwm-flicker-improvement-by-51-threshold",
			&mi_cfg->pwm_flicker_improvement_by_51_threshold))
		mi_cfg->pwm_flicker_improvement_by_51_threshold = 0;

	mi_cfg->dc_feature_enable = of_property_read_bool(np, "mi,dc-feature-enabled");
	if (!mi_cfg->dc_feature_enable) {
		DISP_DEBUG("mi,dc-feature-enabled not defined\n");
		return rc;
	}

	rc = of_property_read_string(np, "mi,dc-feature-type", &string);
	if (rc) {
		DISP_ERROR("mi,dc-feature-type not defined!\n");
		return -EINVAL;
	}
	if (!strcmp(string, "crc_skip_backlight")) {
		mi_cfg->dc_type = TYPE_CRC_SKIP_BL;
	} else {
		DISP_ERROR("No valid mi,dc-feature-type string\n");
		return -EINVAL;
	}
	mi_cfg->dc_update_flag = of_property_read_bool(np, "mi,dc-update-flag");
	rc = of_property_read_u32(np, "mi,dsi-panel-dc-threshold", &mi_cfg->dc_threshold);
	if (rc)
		mi_cfg->dc_threshold = 440;

	DISP_INFO("dc feature is defined, type: %s, dc threshold: %d, low dbv dc off threshold: %d, pwm flicker improvement by 51 threshold: %d, dc_update_flag: %d\n",
		string, mi_cfg->dc_threshold, mi_cfg->low_dbv_dc_off_threshold,
		mi_cfg->pwm_flicker_improvement_by_51_threshold,
		mi_cfg->dc_update_flag);
	return rc;
}

static int mi_dsi_panel_parse_backlight_config(struct dsi_panel *panel)
{
	int rc = 0;
	struct device_node *np;
	struct mi_dsi_panel_cfg *mi_cfg = &panel->mi_panel.mi_cfg;

	np = panel->mipi_device.dev.of_node;
	mi_cfg->disable_ic_dimming = of_property_read_bool(np, "mi,disable-ic-dimming-flag");
	rc = of_property_read_u32(np, "mi,panel-ic-dimming-dbv-threshold",
		&mi_cfg->ic_dimming_dbv_threshold);
	if (rc)
		mi_cfg->ic_dimming_dbv_threshold = 0;
	rc = of_property_read_u32(np, "mi,panel-on-dimming-delay", &mi_cfg->panel_on_dimming_delay);
	if (rc)
		mi_cfg->panel_on_dimming_delay = 0;
	rc = of_property_read_u32(np, "mi,doze-hbm-dbv-level", &mi_cfg->doze_hbm_dbv_level);
	if (rc)
		mi_cfg->doze_hbm_dbv_level = 0;
	rc = of_property_read_u32(np, "mi,doze-lbm-dbv-level", &mi_cfg->doze_lbm_dbv_level);
	if (rc)
		mi_cfg->doze_lbm_dbv_level = 0;
	rc = of_property_read_u32(np, "mi,max-brightness-clone", &mi_cfg->max_brightness_clone);
	if (rc)
		mi_cfg->max_brightness_clone = DEFAULT_MAX_BRIGHTNESS_CLONE;
	rc = of_property_read_u32(np, "mi,max-brightness-normal", &mi_cfg->bl_normal_max);
	if (rc)
		mi_cfg->bl_normal_max = 0;
	rc = of_property_read_u32(np, "mi,panel-hbm-backlight-threshold", &mi_cfg->hbm_backlight_threshold);
	if (rc)
		mi_cfg->hbm_backlight_threshold = 8192;
	mi_cfg->count_hbm_by_backlight = of_property_read_bool(np, "mi,panel-count-hbm-by-backlight-flag");
	mi_cfg->hwc_set_doze_brightness = of_property_read_bool(np, "mi,hwc-set-doze-brightness");
	mi_cfg->xeq_enabled = of_property_read_bool(np, "mi,dsi-panel-xeq-enabled");
	mi_cfg->resume_first_backlight_send_in_lp_mode = of_property_read_bool(np,
			"mi,resume-first-backlight-send-in-lp-mode");

	DISP_INFO("disable_ic_dimming=%d, max_brightness_clone=%d, bl_normal_max=%d, hbm_backlight_threshold=%d,"
		"count_hbm_by_backlight=%d, hwc_set_doze_brightness=%d, xeq_enabled=%d\n",
		mi_cfg->disable_ic_dimming, mi_cfg->max_brightness_clone, mi_cfg->bl_normal_max,
		mi_cfg->hbm_backlight_threshold, mi_cfg->count_hbm_by_backlight, mi_cfg->hwc_set_doze_brightness,
		mi_cfg->xeq_enabled);

	return 0;
}

static int mi_dsi_panel_parse_demura_config(struct dsi_panel *panel)
{
	int rc = 0;
	struct device_node *np;
	struct panel_demura_info *demura_info = &panel->mi_panel.mi_cfg.demura_info;

	np = panel->mipi_device.dev.of_node;
	rc = of_property_read_u32(np, "mi,panel-demura-change-dbv-threshold",
			&demura_info->demura_change_dbv_threshold);
	if (rc)
		demura_info->demura_change_dbv_threshold = 0;

	DISP_INFO("demura_change_dbv_threshold is %d\n",
			demura_info->demura_change_dbv_threshold);

	return rc;
}

/**
 * mi_dsi_panel_parse_dbi_config - Parse DBI configuration from device tree
 * @panel: Pointer to dsi_panel structure
 *
 * This function parses the following DTS properties:
 * - mi,dsi-dbi-feature-enable: DBI feature enable flag
 * - mi,dsi-dbi-temp1-threshold to mi,dsi-dbi-temp6-threshold: Temperature thresholds
 *
 * Returns: 0 on success, negative error code on failure
 */
static int mi_dsi_panel_parse_dbi_config(struct dsi_panel *panel)
{
	int rc = 0;
	struct device_node *np;
	struct mi_dsi_panel_cfg *mi_cfg = &panel->mi_panel.mi_cfg;
	u32 temp_threshold = 0;
	int i = 0;

	if (!panel) {
		DISP_ERROR("invalid params\n");
		return -EINVAL;
	}

	np = panel->mipi_device.dev.of_node;

	/* Parse DBI feature enable */
	mi_cfg->dbi_feature_enabled = of_property_read_bool(np, "mi,dsi-dbi-feature-enable");
	DSI_INFO("DBI feature enabled: %d\n", mi_cfg->dbi_feature_enabled);

	/* Initialize temperature thresholds with default values */
	mi_cfg->dbi_temp_thresholds[0] = 32;  /* temp1: < 32°C */
	mi_cfg->dbi_temp_thresholds[1] = 36;  /* temp2: 32-36°C */
	mi_cfg->dbi_temp_thresholds[2] = 40;  /* temp3: 36-40°C */
	mi_cfg->dbi_temp_thresholds[3] = 45;  /* temp4: 40-45°C */
	mi_cfg->dbi_temp_thresholds[4] = 50;  /* temp5: 45-50°C */
	mi_cfg->dbi_temp_thresholds[5] = 55;  /* temp6: 50-55°C */
	mi_cfg->dbi_temp_threshold_count = 6;

	/* Parse temperature thresholds if DBI feature is enabled */
	if (mi_cfg->dbi_feature_enabled) {
		/* Parse temp1 threshold */
		rc = of_property_read_u32(np, "mi,dsi-dbi-temp1-threshold", &temp_threshold);
		if (rc)
			DSI_INFO("Using default temp1 threshold: %d\n", mi_cfg->dbi_temp_thresholds[0]);
		else
			mi_cfg->dbi_temp_thresholds[0] = temp_threshold;

		/* Parse temp2 threshold */
		rc = of_property_read_u32(np, "mi,dsi-dbi-temp2-threshold", &temp_threshold);
		if (rc)
			DSI_INFO("Using default temp2 threshold: %d\n", mi_cfg->dbi_temp_thresholds[1]);
		else
			mi_cfg->dbi_temp_thresholds[1] = temp_threshold;

		/* Parse temp3 threshold */
		rc = of_property_read_u32(np, "mi,dsi-dbi-temp3-threshold", &temp_threshold);
		if (rc)
			DSI_INFO("Using default temp3 threshold: %d\n", mi_cfg->dbi_temp_thresholds[2]);
		else
			mi_cfg->dbi_temp_thresholds[2] = temp_threshold;

		/* Parse temp4 threshold */
		rc = of_property_read_u32(np, "mi,dsi-dbi-temp4-threshold", &temp_threshold);
		if (rc)
			DSI_INFO("Using default temp4 threshold: %d\n", mi_cfg->dbi_temp_thresholds[3]);
		else
			mi_cfg->dbi_temp_thresholds[3] = temp_threshold;

		/* Parse temp5 threshold */
		rc = of_property_read_u32(np, "mi,dsi-dbi-temp5-threshold", &temp_threshold);
		if (rc)
			DSI_INFO("Using default temp5 threshold: %d\n", mi_cfg->dbi_temp_thresholds[4]);
		else
			mi_cfg->dbi_temp_thresholds[4] = temp_threshold;

		/* Parse temp6 threshold */
		rc = of_property_read_u32(np, "mi,dsi-dbi-temp6-threshold", &temp_threshold);
		if (rc)
			DSI_INFO("Using default temp6 threshold: %d\n", mi_cfg->dbi_temp_thresholds[5]);
		else
			mi_cfg->dbi_temp_thresholds[5] = temp_threshold;

		/* Validate temperature thresholds are in ascending order */
		for (i = 1; i < 6; i++) {
			if (mi_cfg->dbi_temp_thresholds[i] <= mi_cfg->dbi_temp_thresholds[i-1]) {
				DSI_WARN("Temperature thresholds not in ascending order, using defaults\n");
				mi_cfg->dbi_temp_thresholds[0] = 32;
				mi_cfg->dbi_temp_thresholds[1] = 36;
				mi_cfg->dbi_temp_thresholds[2] = 40;
				mi_cfg->dbi_temp_thresholds[3] = 45;
				mi_cfg->dbi_temp_thresholds[4] = 50;
				mi_cfg->dbi_temp_thresholds[5] = 55;
				break;
			}
		}

		DSI_INFO("DBI temperature thresholds: %d, %d, %d, %d, %d, %d\n",
			 mi_cfg->dbi_temp_thresholds[0], mi_cfg->dbi_temp_thresholds[1],
			 mi_cfg->dbi_temp_thresholds[2], mi_cfg->dbi_temp_thresholds[3],
			 mi_cfg->dbi_temp_thresholds[4], mi_cfg->dbi_temp_thresholds[5]);
	} else {
		DSI_INFO("DBI feature is disabled, skipping temperature threshold parsing\n");
	}

	return 0;
}

int mi_dsi_panel_parse_config(struct dsi_panel *panel)
{
	int rc = 0;
	int copy_len = 0;
	const char *string;
	struct device_node *np;
	struct mi_dsi_panel_cfg *mi_cfg;

	if (!panel) {
		DISP_ERROR("Invalid panel or mi_cfg pointer\n");
		return -EINVAL;
	}

	mi_cfg = &panel->mi_panel.mi_cfg;

	if (!panel->mipi_device.dev.of_node) {
		DISP_ERROR("Invalid device node\n");
		return -EINVAL;
	}

	np = panel->mipi_device.dev.of_node;

	rc = of_property_read_u64(np, "mi,panel-id", &mi_cfg->mi_panel_id);
	if (rc) {
		mi_cfg->mi_panel_id = 0;
		DISP_INFO("mi,panel-id not specified\n");
	} else {
		DISP_DEBUG("mi,panel-id is 0x%llx (%s)\n",
			mi_cfg->mi_panel_id, mi_get_panel_id_name(mi_cfg->mi_panel_id));
	}

	mi_cfg->panel_build_id_read_needed =
		of_property_read_bool(np, "mi,panel-build-id-read-needed");
	if (mi_cfg->panel_build_id_read_needed) {
		rc = dsi_panel_parse_build_id_read_config(panel);
		if (rc) {
			mi_cfg->panel_build_id_read_needed = false;
			DISP_ERROR("[%s] failed to get panel build id read infos, rc=%d\n",
					panel->panel_info.name, rc);
		}
	}
	rc = dsi_panel_parse_cell_id_read_config(panel);
	if (rc) {
		DISP_ERROR("[%s] failed to get panel cell id read infos, rc=%d\n",
			panel->panel_info.name, rc);
	}
	rc = dsi_panel_parse_wp_reg_read_config(panel);
	if (rc) {
		DISP_ERROR("[%s] failed to get panel wp read infos, rc=%d\n",
			panel->panel_info.name, rc);
	}

	rc = dsi_panel_parse_lockdown_read_config(panel);
	if (rc) {
		DISP_INFO("[%s] failed to get panel lockdown read infos, rc=%d\n",
			panel->panel_info.name, rc);
	}

	rc = dsi_panel_parse_dc_sync_read_config(panel);
	if (rc) {
		DISP_INFO("[%s] failed to get dc sync read infos, rc=%d\n",
			panel->panel_info.name, rc);
	}

	rc = of_property_read_u32(np, "mi,panel-reset-post-off-delay",
			&mi_cfg->reset_post_off_delay);
	if (rc) {
		mi_cfg->reset_post_off_delay = 0;
		DISP_DEBUG("mi,panel-reset-post-off-delay not specified\n");
	} else {
		DISP_DEBUG("mi,panel-reset-post-off-delay is %d\n",
				mi_cfg->reset_post_off_delay);
	}

	mi_cfg->fps_change_notify_enabled =
			of_property_read_bool(np, "mi,fps-change-notify-enabled");
	DISP_DEBUG("fps_change_notify_enabled = %d\n", mi_cfg->fps_change_notify_enabled);

	mi_cfg->is_tddi_flag = false;
	mi_cfg->panel_dead_flag = false;
	mi_cfg->tddi_doubleclick_flag = false;
	mi_cfg->is_tddi_flag = of_property_read_bool(np, "mi,is-tddi-flag");
	if (mi_cfg->is_tddi_flag)
		DISP_DEBUG("panel is tddi\n");

	memset(panel->mi_panel.lockdown_config.lockdown_info, 0,
		sizeof(panel->mi_panel.lockdown_config.lockdown_info));
	panel->mi_panel.lockdown_config.lockdown_info_len = 0;

	rc = of_property_read_string(np, "mi,dsi-panel-backplane-technology", &string); /* LTPO/LTPS ... */
	if (!rc) {
		copy_len = strlen(string);
		if (copy_len >= sizeof(panel->mi_panel.panel_backplane_technology))
			copy_len = sizeof(panel->mi_panel.panel_backplane_technology) - 1;
		memcpy(panel->mi_panel.panel_backplane_technology, string, copy_len);
		panel->mi_panel.panel_backplane_technology[copy_len] = '\0';
	} else {
		DISP_ERROR("failed to get panel backplane technology, rc=%d\n", rc);
		memcpy(panel->mi_panel.panel_backplane_technology, "NULL", sizeof("NULL"));
	}
	mi_dsi_panel_parse_round_corner_config(panel);
	mi_dsi_panel_parse_flat_config(panel);
	mi_dsi_panel_parse_dc_config(panel);
	mi_dsi_panel_parse_backlight_config(panel);
	mi_dsi_panel_parse_demura_config(panel);
	mi_dsi_panel_parse_dbi_config(panel);  /* Add DBI config parsing */

	return rc;
}
