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
#ifndef __XR_TSENSOR_H__
#define __XR_TSENSOR_H__

#include <linux/types.h>

#if IS_ENABLED(CONFIG_XRING_SOC_THERMAL)
int xr_tsens_read_temp(int id, int *temp);
#else
static inline int xr_tsens_read_temp(int id, int *temp)
{
	return -EINVAL;
}
#endif

int thermal_low_temp_notifier_register(struct notifier_block *nb);
int thermal_low_temp_notifier_unregister(struct notifier_block *nb);

#ifdef CONFIG_XRING_SOC_THERMAL_BCL
u32 xr_thermal_bcl_soc_power_get(void);
#else
static inline u32 xr_thermal_bcl_soc_power_get(void)
{
	return 0;
}
#endif

#endif
