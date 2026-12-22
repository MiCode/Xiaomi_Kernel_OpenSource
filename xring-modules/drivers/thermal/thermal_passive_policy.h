/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 */
#ifndef __XR_THERMAL_PASSIVE_POLICY_H__
#define __XR_THERMAL_PASSIVE_POLICY_H__

#include <linux/cpumask.h>
#include <linux/spinlock.h>
#include <linux/notifier.h>

#include "xr_soc_tm.h"

struct thermal_passive_policy_data {
	bool policy_init;
	cpumask_t cpu_hp_mask;			//cpu hp state
	cpumask_t cpu_pause_mask;		//cpu pause state
	cpumask_t cpu_hp_enable_mask;		//enable certain cpus hp
	cpumask_t cpu_pause_enable_mask;	//enable certain cpus pause

	struct xr_thermal_data *data;

	struct notifier_block nb;
	spinlock_t state_lock;
};

int thermal_passive_policy_init(struct xr_thermal_data *data);
void thermal_passive_policy_deinit(struct xr_thermal_data *data);
void thermal_passive_policy_pause_enable_mask_update(cpumask_t *cpumask);
void thermal_passive_policy_hp_enable_mask_update(cpumask_t *cpumask);

#endif // __XR_THERMAL_PASSIVE_POLICY_H__
