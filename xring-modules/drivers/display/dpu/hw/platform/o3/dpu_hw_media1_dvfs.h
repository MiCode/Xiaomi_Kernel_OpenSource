/* SPDX-License-Identifier: GPL-2.0 */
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

#ifndef _DPU_HW_MEDIA1_DVFS_H_
#define _DPU_HW_MEDIA1_DVFS_H_

#include "dpu_hw_dvfs_ops.h"

struct dpu_hw_dvfs_ops {
	/**
	 * dvfs_init - init dpu dvfs
	 * @profile: the boot up profile id
	 * @volt: boot up volt value (mv), only used for AVS
	 */
	void (*dvfs_init)(int profile, int volt);

	/**
	 * dvfs_deinit - deinit dpu dvfs
	 */
	void (*dvfs_deinit)(void);

	/**
	 * dvfs_enable - enable dpu dvfs
	 */
	int (*dvfs_enable)(void);

	/**
	 * dvfs_disable - disable dpu dvfs
	 */
	int (*dvfs_disable)(void);

	/**
	 * base_profile_update - update dpu profile to selected profile
	 */
	int (*base_profile_update)(int profile);

	/**
	 * idle_profile_update - update idle profile base on frame rate
	 */
	void (*idle_profile_update)(int profile);

	/**
	 * volt_dump - dump dpu dvfs volt info
	 */
	void (*volt_dump)(int cnt);

	/**
	 * timeout_handler - handle dvfs timeout
	 */
	void (*timeout_handler)(void);

	/**
	 * profile_table_update - update dpu dvfs profile table
	 */
	void (*profile_table_update)(struct dpu_update_profile_table_info *update_profile_table_info);

	/**
	 * get_avs_val - get avs value
	 */
	void (*get_avs_val)(struct avs_val_info *avs_val_info);

	/**
	 * get_volt_info - get voltage and register value for a given profile
	 */
	void (*get_volt_info)(uint32_t profile, uint32_t *volt_val, uint32_t *reg_val);

	/**
	 * show_profile_table - show dpu dvfs profile table
	 */
	void (*show_profile_table)(void);

	/**
	 * set_lock_volt - set lock voltage state
	 */
	void (*set_lock_volt)(bool lock);
};

/**
 * dpu_hw_dvfs - handle of dvfs module
 * @ops: dvfs supported operations
 */
struct dpu_hw_dvfs {
	struct dpu_hw_dvfs_ops ops;
};

struct dpu_hw_dvfs *dpu_hw_dvfs_init(void);
void dpu_hw_dvfs_deinit(struct dpu_hw_dvfs *hw_dvfs);

#endif /* _DPU_HW_MEDIA1_DVFS_H_ */
