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

#ifndef _DPU_POWER_SENSORHUB_H_
#define _DPU_POWER_SENSORHUB_H_

#include <linux/kernel.h>

/**
 * dpu_sensorhub_init - init dpu sensorhub manager
 *
 * Return: 0 for succ, else for failed
 */
int dpu_sensorhub_init(void);

/**
 * dpu_sensorhub_deinit - deinit dpu sensorhub manager
 */
void dpu_sensorhub_deinit(void);

/**
 * dsi_poweron_status_safe_set - set dsi poweron status to sc register
 * Return: 0 for succ, else for failed
 */
int dsi_poweron_status_safe_set(void);

/**
 * dsi_poweroff_status_safe_set - set dsi poweroff status to sc register
 *
 * Return: 0 for succ, else for failed
 */
int dsi_poweroff_status_safe_set(void);

#endif
