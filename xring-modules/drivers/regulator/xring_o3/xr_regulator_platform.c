// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 *
 */
#include <linux/types.h>
#include <dt-bindings/xring/platform-specific/ip_regulator/power_flow.h>
#include "../xr_regulator_internal.h"

void xr_regulator_platform_deinit(void)
{
	power_flow_deinit();
}

int xr_regulator_platform_init(void)
{
	int ret;

	ret = power_flow_init();

	return ret;
}

