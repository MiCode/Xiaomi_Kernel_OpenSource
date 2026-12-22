// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#include <linux/init.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/kernel.h>
#include <soc/xring/securelib/securec.h>
#include <dt-bindings/xring/platform-specific/sensorhub_dts.h>
#include <dt-bindings/xring/platform-specific/sensorhub_ddr_layout.h>
#include <linux/io.h>
#include "shub_private_dts.h"

#define DSI_PHY_4LANE    3
#define AMPLITUDE_200MV  3
#define DSI_BL_LEVEL_MAX 65535

enum phy_select {
	SNPS_CDPHY_ASIC = 0x0,
	SNPS_CDPHY_FPGA,
	XILINX_DPHY,
};

enum dsi_phy_clk_type {
	DSI_PHY_CONTINUOUS_CLK = 0,
	DSI_PHY_NON_CONTINUOUS_CLK,
};

enum video_mode_type {
	NON_BURST_WITH_SYNC_PULSES = 0,
	NON_BURST_WITH_SYNC_EVENTS,
	BURST_MODE,
	VID_MODE_TYPE_MAX,
};

enum dsi_phy_type {
	DSI_PHY_TYPE_DPHY = 0,
	DSI_PHY_TYPE_CPHY,
	DSI_PHY_TYPE_MAX,
};

enum dsi_display_type {
	DSI_DISPLAY_PRIMARY = 0,
	DSI_DISPLAY_SECONDARY,
	DSI_DISPLAY_MAX,
};

struct display_node_info {
	struct device_node *dsi_phy_node;
	struct device_node *dsi_tmg_node;
	struct device_node *dsi_panel_node;
	uint32_t index;
	uint32_t display_enable;
};

static struct device_node *dpu_aod_node_get(void)
{
	char *dpu_aod_node_name = "xring,dpu-sh-aod";
	struct device_node *dpu_aod_node;

	dpu_aod_node = of_find_compatible_node(NULL, NULL, dpu_aod_node_name);
	if (!dpu_aod_node) {
		pr_err("[SH_DPU] %s not found!\n", dpu_aod_node_name);
		return NULL;
	}

	if (!of_device_is_available(dpu_aod_node))
		return NULL;

	return dpu_aod_node;
}

static struct device_node *dsi_panel_node_get(struct device_node *dsi_display_node)
{
	struct device_node *dsi_panel_node;
	const char *ret_name;

	if (of_property_read_string(dsi_display_node, "sel_lcd_name", &ret_name)) {
		pr_err("[SH_DPU] sel_lcd_name not found!\n");
		return NULL;
	}

	pr_info("[SH_DPU] success get sel_lcd_name: %s", ret_name);
	dsi_panel_node = of_find_node_by_name(dsi_display_node, ret_name);
	if (!dsi_panel_node) {
		pr_err("[SH_DPU] failed to find dsi panel node: %s!\n", ret_name);
		return NULL;
	}
	return dsi_panel_node;
}

static struct device_node *dsi_timing_node_get(struct device_node *dsi_panel_node)
{
	char *dsi_timing_node_name = "dsi-display-timings";
	struct device_node *dsi_tmg_node = NULL;

	dsi_tmg_node = of_find_node_by_name(dsi_panel_node, dsi_timing_node_name);
	if (dsi_tmg_node == NULL) {
		pr_err("[SH_DPU] %s not found!\n", dsi_timing_node_name);
		return NULL;
	}
	return dsi_tmg_node;
}

static uint32_t display_type_get(struct device_node *node)
{
	const char *ret_name = NULL;

	ret_name = of_get_property(node, "type", NULL);
	if (ret_name) {
		if (!strcmp(ret_name, "primary"))
			return DSI_DISPLAY_PRIMARY;
		else if (!strcmp(ret_name, "secondary"))
			return DSI_DISPLAY_SECONDARY;
	}
	return DSI_DISPLAY_MAX;
}

static int display_node_info_get(struct display_node_info *node_info)
{
	struct device_node *node_temp = NULL;
	uint32_t index_temp = 0;
	uint32_t index = 0;

	node_info[0].index = 0;
	node_info[1].index = 1;

	for_each_compatible_node(node_temp, NULL, "xring,dsi-display") {
		if (of_device_is_available(node_temp)) {
			index = display_type_get(node_temp);
			index = (index < DSI_DISPLAY_MAX) ? index : index_temp;

			node_info[index].dsi_panel_node = dsi_panel_node_get(node_temp);
			node_info[index].dsi_tmg_node = dsi_timing_node_get(node_info[index].dsi_panel_node);
			if (!node_info[index].dsi_panel_node || !node_info[index].dsi_tmg_node) {
				pr_info("[SH_DPU] failed to init tmg/panel node\n");
				return -EINVAL;
			}
			node_info[index].display_enable = true;
		}
		index_temp++;
	}

	node_temp = NULL;
	for_each_compatible_node(node_temp, NULL, "xring,dsi-phy") {
		if (of_property_read_u32(node_temp, "cell-index", &index)) {
			pr_info("[SH_DPU] failed to get phy cell-index\n");
			return -EINVAL;
		}
		node_info[index].dsi_phy_node = node_temp;
	}
	return 0;
}

static int display_dsi_timing_parse(struct display_node_info *node_info,
		struct sh_dts_display_info *info)
{
	uint32_t timing_hpw, timing_hbp, timing_hfp, timing_vpw;
	uint32_t timing_vbp, timing_vfp, hdisplay, vdisplay;
	struct device_node *dsi_tmg_node = node_info->dsi_tmg_node;
	struct device_node *dsi_panel_node = node_info->dsi_panel_node;
	struct device_node *timing_default_np = NULL;
	uint32_t index = node_info->index;

	timing_default_np = of_get_child_by_name(dsi_tmg_node, "default_index_00");
	if (timing_default_np == NULL) {
		pr_err("[SH_DPU] node default_index_00 is null\n");
		return -EINVAL;
	}

	if (of_property_read_u32(dsi_panel_node, "dsi-panel-width", &hdisplay)) {
		pr_err("[SH_DPU] parse dsi-panel-width failed\n");
		return -EINVAL;
	}
	info->timing[index].timing_hact = hdisplay;

	if (of_property_read_u32(dsi_panel_node, "dsi-panel-height", &vdisplay)) {
		pr_err("[SH_DPU] parse dsi-panel-height failed\n");
		return -EINVAL;
	}
	info->timing[index].timing_vact = vdisplay;

	if (of_property_read_u32(timing_default_np, "dsi-panel-h-pulse-width", &timing_hpw)) {
		pr_err("[SH_DPU] failed to get dsi-panel-h-pulse-width!\n");
		return -EINVAL;
	}
	info->timing[index].timing_hsa = timing_hpw;

	if (of_property_read_u32(timing_default_np, "dsi-panel-h-back-porch", &timing_hbp)) {
		pr_err("[SH_DPU] failed to get dsi-panel-h-back-porch!\n");
		return -EINVAL;
	}
	info->timing[index].timing_hbp = timing_hbp;

	if (of_property_read_u32(timing_default_np, "dsi-panel-h-front-porch", &timing_hfp)) {
		pr_err("[SH_DPU] failed to get dsi-panel-h-front-porch!\n");
		return -EINVAL;
	}
	info->timing[index].timing_hfp = timing_hfp;

	if (of_property_read_u32(timing_default_np, "dsi-panel-v-pulse-width", &timing_vpw)) {
		pr_err("[SH_DPU] failed to get dsi-panel-v-pulse-width!\n");
		return -EINVAL;
	}
	info->timing[index].timing_vsa = timing_vpw;

	if (of_property_read_u32(timing_default_np, "dsi-panel-v-back-porch", &timing_vbp)) {
		pr_err("[SH_DPU] failed to get dsi-panel-v-back-porch!\n");
		return -EINVAL;
	}
	info->timing[index].timing_vbp = timing_vbp;

	if (of_property_read_u32(timing_default_np, "dsi-panel-v-front-porch", &timing_vfp)) {
		pr_err("[SH_DPU] failed to get dsi-panel-v-front-porch!\n");
		return -EINVAL;
	}
	info->timing[index].timing_vfp = timing_vfp;
	return 0;
}

static int display_dsi_ctrl_parse(struct display_node_info *node_info,
		struct sh_dts_display_info *info)
{
	info->ctrl[node_info->index].hs_link_en = false;
	info->ctrl[node_info->index].manual_mode_en = false;
	info->ctrl[node_info->index].auto_calc_en = false;
	return 0;
}

static int display_dsi_phy_parse(struct display_node_info *node_info,
		struct sh_dts_display_info *info)
{
	struct device_node *dsi_phy_node = node_info->dsi_phy_node;
	uint32_t index = node_info->index;
	const char *ret_name = NULL;

	ret_name = of_get_property(dsi_phy_node, "hw-platform", NULL);
	if (ret_name == NULL) {
		info->phy[index].phy_select = XILINX_DPHY;
		pr_warn("[SH_DPU] set default phy select as xilinx dphy\n");
	} else {
		if (!strcmp(ret_name, "snps_asic"))
			info->phy[index].phy_select = SNPS_CDPHY_ASIC;
		else if (!strcmp(ret_name, "snps_fpga"))
			info->phy[index].phy_select = SNPS_CDPHY_FPGA;
		else if (!strcmp(ret_name, "xilinx"))
			info->phy[index].phy_select = XILINX_DPHY;
		else {
			pr_err("[SH_DPU] get invalid phy platform: %s\n", ret_name);
			return -EINVAL;
		}
	}

	if (of_property_read_u32(dsi_phy_node, "ppi-width", &info->phy[index].phy_ppi_width)) {
		pr_warn("[SH_DPU] read dsi phy ppi_width Failed, set default to 8\n");
		info->phy[index].phy_ppi_width = 8;
	}

	return 0;
}

static int display_dsi_panel_parse(struct display_node_info *node_info,
		struct sh_dts_display_info *info)
{
	struct device_node *dsi_panel_node = node_info->dsi_panel_node;
	uint32_t actual_brightness_max_level = 0;
	uint32_t index = node_info->index;
	const char *ret_name = NULL;
	uint8_t port_mask = 0;

	info->panel[index].enable = true;

	if (of_property_read_string(dsi_panel_node, "dsi-panel-dsc-compression-mode", (const char **)&ret_name)) {
		pr_warn("[SH_DPU] panel not support dsc\n");
		info->ctrl[index].dsc_en = false;
	} else {
		if (!strcmp(ret_name, "dsc"))
			info->ctrl[index].dsc_en = true;
		else
			info->ctrl[index].dsc_en = false;
	}

	if (of_property_read_u32(dsi_panel_node, "dsi-panel-bpp", &info->ctrl[index].dsi_panel_bpp)) {
		pr_warn("[SH_DPU] failed to get dsi-panel-bpp, set as default 24\n");
		info->ctrl[index].dsi_panel_bpp = 24;
	}

	if (of_property_read_string(dsi_panel_node, "dsi-panel-type", (const char **)&ret_name)) {
		pr_warn("[SH_DPU] failed to parse dsi-panel-type, set as default: cmd mode\n");
		info->ctrl[index].is_video_mode = false;
	} else {
		if (!strcmp(ret_name, "dsi_video_mode"))
			info->ctrl[index].is_video_mode = true;
		else if (!strcmp(ret_name, "dsi_cmd_mode"))
			info->ctrl[index].is_video_mode = false;
		else {
			pr_err("[SH_DPU] invalid panel ctrl mode: %s\n", ret_name);
			return -EINVAL;
		}
	}

	info->ctrl[index].video_mode_type = NON_BURST_WITH_SYNC_PULSES;
	if (info->ctrl[index].is_video_mode) {
		if (of_property_read_string(dsi_panel_node, "dsi-burst-mode", (const char **)&ret_name)) {
			pr_warn("[SH_DPU] set default dsi-burst-mode: non burst with sync pulses\n");
			info->ctrl[index].video_mode_type = NON_BURST_WITH_SYNC_PULSES;
		} else {
			if (!strcmp(ret_name, "non_burst_sync_events"))
				info->ctrl[index].video_mode_type = NON_BURST_WITH_SYNC_EVENTS;
			else if (!strcmp(ret_name, "non_burst_sync_pulses"))
				info->ctrl[index].video_mode_type = NON_BURST_WITH_SYNC_PULSES;
			else if (!strcmp(ret_name, "burst_mode"))
				info->ctrl[index].video_mode_type = BURST_MODE;
			else {
				pr_err("[SH_DPU] invalid transmit mode: %s\n", ret_name);
				return -EINVAL;
			}
		}
	}

	if (of_property_read_u32(dsi_panel_node, "dsi-panel-pixel-clock", &info->ctrl[index].ipi_clk)) {
		pr_warn("[SH_DPU] set default dsi-panel-pixel-clock: 0\n");
		info->ctrl[index].ipi_clk = 0;
	}

	if (of_property_read_u32(dsi_panel_node, "dsi-panel-pixel-clock-div", &info->ctrl[index].ipi_clk_div)) {
		pr_warn("[SH_DPU] set default dsi-panel-pixel-clock-div: 0\n");
		info->ctrl[index].ipi_clk_div = 0;
	}

	if (of_property_read_string(dsi_panel_node, "dsi-panel-name", (const char **)&ret_name)) {
		pr_warn("[SH_DPU] set dsi-panel-name as default: dsi_panel_default\n");
		info->panel[index].is_fake_panel = true;
	} else {
		if (!strcmp(ret_name, "fake_dsi_panel"))
			info->panel[index].is_fake_panel = true;
		else
			info->panel[index].is_fake_panel = false;
	}

	if (of_property_read_string(dsi_panel_node, "dsi-panel-backlight-setting-type", (const char **)&ret_name)) {
		pr_warn("[SH_DPU] get default backlight setting type: cmd\n");
		info->panel[index].is_cmd_backlight_send_mode = true;
	} else {
		if (!strcmp(ret_name, "cmd"))
			info->panel[index].is_cmd_backlight_send_mode = true;
		else if (!strcmp(ret_name, "i2c"))
			info->panel[index].is_cmd_backlight_send_mode = false;
		else {
			pr_err("[SH_DPU] invalid backlight setting type: %s\n", ret_name);
			return -EINVAL;
		}
	}

	if (of_property_read_u32(dsi_panel_node, "dsi-panel-brightness-min-level",
			&info->panel[index].brightness_min_level)) {
		pr_warn("[SH_DPU] set default dsi-panel-brightness-min-level: 0\n");
		info->panel[index].brightness_min_level = 0;
	}

	if (of_property_read_u32(dsi_panel_node, "dsi-panel-brightness-max-level",
			&info->panel[index].brightness_max_level)) {
		info->panel[index].brightness_max_level = DSI_BL_LEVEL_MAX;
		pr_warn("[SH_DPU] set default dsi-panel-brightness-max-level: %d\n", DSI_BL_LEVEL_MAX);
	}

	if (!of_property_read_u32(dsi_panel_node, "dsi-panel-actual-brightness-max-level",
			&actual_brightness_max_level)) {
		if (info->panel[index].brightness_max_level > actual_brightness_max_level)
			info->panel[index].brightness_max_level = actual_brightness_max_level;
	}

	if (of_property_read_u8(dsi_panel_node, "dsi-panel-port-mask", &port_mask)) {
		pr_warn("[SH_DPU] Failed to get port mask, set it as default 0x1(dsi-0)\n");
		info->panel[index].dsi_port_mask = 0x1;
	} else
		info->panel[index].dsi_port_mask = port_mask;

	info->ctrl[index].bta_en = of_property_read_bool(dsi_panel_node, "dsi-panel-bta-enable");
	info->ctrl[index].eotp_en = of_property_read_bool(dsi_panel_node, "dsi-panel-eotp-enable");

	if (of_property_read_u32(dsi_panel_node, "dsi-panel-lane-number", &info->phy[index].phy_lanes_num)) {
		pr_warn("[SH_DPU] set default dsi-panel-lane-number: 4LANE\n");
		info->phy[index].phy_lanes_num = DSI_PHY_4LANE;
	}

	if (of_property_read_string(dsi_panel_node, "dsi-panel-clk-type", (const char **)&ret_name)) {
		pr_warn("[SH_DPU] set default dsi-panel-clk-type: continuous clk\n");
		info->phy[index].phy_clk_type = DSI_PHY_CONTINUOUS_CLK;
	} else {
		if (!strcmp(ret_name, "continuous")) {
			info->phy[index].phy_clk_type = DSI_PHY_CONTINUOUS_CLK;
		} else if (!strcmp(ret_name, "non_continuous")) {
			info->phy[index].phy_clk_type = DSI_PHY_NON_CONTINUOUS_CLK;
		} else {
			pr_err("[SH_DPU] invalid panel phy type: %s\n", ret_name);
			return -EINVAL;
		}
	}

	if (of_property_read_u32(dsi_panel_node, "dsi-panel-phy-amplitude", &info->phy[index].phy_amplitude)) {
		pr_warn("[SH_DPU] set default dsi-panel-phy-amplitude: AMPLITUDE_200MV\n");
		info->phy[index].phy_amplitude = AMPLITUDE_200MV;
	}

	if (of_property_read_u32(dsi_panel_node, "dsi-panel-lane-rate", &info->phy[index].phy_hs_speed)) {
		pr_err("[SH_DPU] failed to get dsi-panel-lane-rate!\n");
		return -EINVAL;
	}

	info->phy[index].phy_sys_clk = 208900000;
	info->phy[index].phy_lp_speed = 17400000;

	if (of_property_read_u32(dsi_panel_node, "dsi-panel-phy-oa-setr", &info->phy[index].phy_oa_setr)) {
		pr_warn("[SH_DPU] set default dsi-panel-phy-oa-setr: 0\n");
		info->phy[index].phy_oa_setr = 0;
	}

	if (of_property_read_u32(dsi_panel_node, "dsi-panel-phy-eqb", &info->phy[index].phy_eqb)) {
		pr_warn("[SH_DPU] set default dsi-panel-phy-eqb: 0\n");
		info->phy[index].phy_eqb = 0;
	}

	if (of_property_read_u32(dsi_panel_node, "dsi-panel-phy-eqa", &info->phy[index].phy_eqa)) {
		pr_warn("[SH_DPU] set default dsi-panel-phy-eqa: 0\n");
		info->phy[index].phy_eqa = 0;
	}

	if (of_property_read_string(dsi_panel_node, "dsi-panel-phy-type", (const char **)&ret_name)) {
		pr_warn("[SH_DPU] set default panel phy type: dphy\n");
		info->phy[index].phy_type = DSI_PHY_TYPE_DPHY;
	} else {
		if (!strcmp(ret_name, "dphy"))
			info->phy[index].phy_type = DSI_PHY_TYPE_DPHY;
		else if (!strcmp(ret_name, "cphy"))
			info->phy[index].phy_type = DSI_PHY_TYPE_CPHY;
		else {
			pr_err("[SH_DPU] invalid panel phy: %s\n", ret_name);
			return -EINVAL;
		}
	}

	return 0;
}

int shub_parse_display_dts(struct device_node *parent, struct sh_bsp_dts *dts_mem_block)
{
	struct sh_dts_display_info *display_info = &dts_mem_block->display_info;
	struct display_node_info node_info[SH_DISPLAY_COUNT_MAX];
	struct device_node *dpu_aod_node = NULL;
	int index = 0;
	int ret = 0;

	memset(display_info, 0, sizeof(struct sh_dts_display_info));

	dpu_aod_node = dpu_aod_node_get();
	if (!dpu_aod_node)
		return 0;

	ret = display_node_info_get(node_info);
	if (ret) {
		pr_err("[SH_DPU] failed to get display node info\n");
		return ret;
	}

	for (index = 0; index < SH_DISPLAY_COUNT_MAX; index++) {
		if (node_info[index].display_enable) {
			ret |= display_dsi_panel_parse(&node_info[index], display_info);
			ret |= display_dsi_timing_parse(&node_info[index], display_info);
		}
		ret |= display_dsi_phy_parse(&node_info[index], display_info);
		ret |= display_dsi_ctrl_parse(&node_info[index], display_info);
		if (ret) {
			pr_err("[SH_DPU] failed to parse sensorhub display[%d]\n", index);
			return ret;
		}
	}

	display_info->sh_aod_enable = true;

	pr_info("[SH_DPU] %s success!\n", __func__);
	return 0;
}
EXPORT_SYMBOL(shub_parse_display_dts);
