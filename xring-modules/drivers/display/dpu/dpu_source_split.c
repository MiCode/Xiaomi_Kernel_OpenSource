// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2026 XiaoMi, Inc.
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

#include "dsi_display.h"
#include "dsi_connector.h"
#include "dpu_kms.h"
#include "dpu_log.h"
#include "dpu_dbg.h"
#include "dpu_source_split.h"

static bool g_source_split_enabled;

bool is_source_split_enabled(void)
{
	return g_source_split_enabled;
}

int dpu_source_split_init(struct dpu_kms *dpu_kms)
{
	struct drm_connector *conn;
	struct dsi_display_info *pinfo;

	conn = dsi_primary_connector_get(dpu_kms->drm_dev);
	if (IS_ERR_OR_NULL(conn)) {
		DPU_ERROR("get primary connector failed\n");
		return -EINVAL;
	}
	pinfo = dsi_display_info_get(conn);
	if (IS_ERR_OR_NULL(pinfo)) {
		DPU_ERROR("get primary panel info failed\n");
		return -EINVAL;
	}

	g_source_split_enabled = pinfo->is_source_split;
	return 0;
}

u32 get_bind_crtc_type(u32 crtc_type)
{
	return crtc_type + 1;
}
