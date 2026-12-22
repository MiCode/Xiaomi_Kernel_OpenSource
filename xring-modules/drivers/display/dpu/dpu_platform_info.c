// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2025 XiaoMi, Inc.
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

#include <linux/of.h>

#include "dpu_log.h"
#include "dpu_platform_info.h"
#include "dpu_hw_ctl_ops.h"

#define FRAME_DURATION_ASIC_MS 300

/* wait acquire fence timeout need bigger than gpu timeout */
#define ASIC_WAIT_ACQUIRE_FENCE_TIMEOUT_MS 11000

enum DPU_PLATFORM_ID {
	DPU_PLATFORM_O3 = 2,
	DPU_PLATFORM_MAX_NUM,
};

struct dpu_platform_info {
	bool initialized;
	u32 platform_id;
	u32 default_frame_timeout_ms;
	u32 acquire_fence_timeout_ms;
	u32 sw_clr_timeout_us;
};

static struct dpu_platform_info g_dpu_platform_info;

static char *get_platform_name(enum DPU_PLATFORM_ID platform_id)
{
	switch (platform_id) {
	case DPU_PLATFORM_O3:
		return "platform_o3";
	default:
		return "platform_o3";
	}
}

int dpu_hw_platform_info_get(struct dpu_kms *dpu_kms)
{
	struct platform_device *pdev;
	struct device_node *np;
	const char *platform_id = "dpu_platform_o3";
	int ret;

	DPU_DEBUG("+\n");
	pdev = to_platform_device(dpu_kms->drm_dev->dev);
	np = pdev->dev.of_node;

	ret = of_property_read_string(np, "platform_id", &platform_id);
	if (ret) {
		if (ret == -EINVAL)
			DPU_INFO("no platform id defined in dt, using default\n");
		else
			DPU_ERROR("failed to get platform_id: %d\n", ret);
	}

	g_dpu_platform_info.platform_id = DPU_PLATFORM_O3;
	g_dpu_platform_info.default_frame_timeout_ms = FRAME_DURATION_ASIC_MS;
	g_dpu_platform_info.acquire_fence_timeout_ms =
			ASIC_WAIT_ACQUIRE_FENCE_TIMEOUT_MS;
	g_dpu_platform_info.sw_clr_timeout_us = ASIC_SW_CLEAR_TIMEOUT_US;

	g_dpu_platform_info.initialized = true;

	DPU_INFO("platform_id is %s, default_frame_timeout_ms: %d, sw_clr_timeout_us: %d\n",
			get_platform_name(g_dpu_platform_info.platform_id),
			g_dpu_platform_info.default_frame_timeout_ms,
			g_dpu_platform_info.sw_clr_timeout_us);

	return 0;
}

u32 get_dpu_default_frame_timeout_ms(void)
{
	if (!g_dpu_platform_info.initialized) {
		DPU_ERROR("platform_info uninitialized\n");
		return FRAME_DURATION_ASIC_MS;
	}

	return g_dpu_platform_info.default_frame_timeout_ms;
}

u32 get_dpu_wait_acquire_fence_timeout_ms(void)
{
	if (!g_dpu_platform_info.initialized) {
		DPU_ERROR("platform_info uninitialized\n");
		return ASIC_WAIT_ACQUIRE_FENCE_TIMEOUT_MS;
	}

	return g_dpu_platform_info.acquire_fence_timeout_ms;
}

bool is_dpu_platform_id_o3(void)
{
	if (!g_dpu_platform_info.initialized) {
		DPU_ERROR("platform_info uninitialized\n");
		return false;
	}

	return g_dpu_platform_info.platform_id == DPU_PLATFORM_O3;
}

u32 dpu_sw_clr_timeout_us_get(void)
{
	if (!g_dpu_platform_info.initialized) {
		DPU_ERROR("platform_info uninitialized\n");
		return 0;
	}

	return g_dpu_platform_info.sw_clr_timeout_us;
}
