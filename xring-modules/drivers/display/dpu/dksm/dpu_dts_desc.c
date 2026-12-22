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

#include <linux/module.h>

#include "dpu_dts_desc.h"

const struct of_device_id dpu_kms_dt_match[] = {
	{ .compatible = "xring,dpu-kms" },
	{},
};
MODULE_DEVICE_TABLE(of, dpu_kms_dt_match);

const struct of_device_id cmdlist_dt_match[] = {
	{ .compatible = "xring,dpu-cmdlist" },
	{},
};
MODULE_DEVICE_TABLE(of, cmdlist_dt_match);

const struct of_device_id dp_of_match[] = {
	{.compatible = "xring,dp-display"},
	{},
};
MODULE_DEVICE_TABLE(of, dp_of_match);

const struct of_device_id dpu_wb_of_match[] = {
	{.compatible = "xring,wb"},
	{},
};
MODULE_DEVICE_TABLE(of, dpu_wb_of_match);

const struct of_device_id dsi_ctrl_dt_match[] = {
	{ .compatible = "xring,dsi-ctrl" },
	{},
};

const struct of_device_id dsi_display_dt_match[] = {
	{ .compatible = "xring,dsi-display" },
	{},
};

const struct of_device_id dsi_phy_dt_match[] = {
	{ .compatible = "xring,dsi-phy" },
	{},
};

const struct of_device_id xupe_wb_dev_of_match[] = {
	{.compatible = "xring,xupe-wb"},
	{},
};
MODULE_DEVICE_TABLE(of, xupe_wb_dev_of_match);

const struct of_device_id veu_wb_dev_of_match[] = {
	{.compatible = "xring,veu-wb"},
	{},
};
MODULE_DEVICE_TABLE(of, veu_wb_dev_of_match);

const char *dis_display_type_to_str(enum dsi_display_type type)
{
	switch (type) {
	case DSI_DISPLAY_PRIMARY:
		return "primary";
	case DSI_DISPLAY_SECONDARY:
		return "secondary";
	case DSI_DISPLAY_MAX:
		return "max";
	default:
		return "Unknown";
	}
}
