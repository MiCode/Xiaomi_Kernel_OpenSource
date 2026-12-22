/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (c) 2023-2023 XRing Technologies Co., Ltd.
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

#ifndef _DPU_HW_DVFS_OPS_H_
#define _DPU_HW_DVFS_OPS_H_

#include "dpu_hw_common.h"

#define DPU_PROFILE_TABLE_UPDATE_BY_VOLT                0
#define DPU_PROFILE_TABLE_UPDATE_BY_AVS                 1
#define DPU_PROFILE_TABLE_UPDATE_BY_VOLT_REG_VAL        2
#define DPU_PROFILE_TABLE_UPDATE_BY_AVS_INIT            3

/**
 * avs_val_info - dpu avs value info
 * @avs_actrl0_val: actrl0 val
 * @avs_actrl0_val: actrl1 val
 */
struct avs_val_info {
	uint32_t avs_actrl0_val;
	uint32_t avs_actrl1_val;
};

/**
 * dpu_update_profile_table_info - update dpu profile table info
 * @avs_val_info: avs value info
 * @update_mode_sel: update mode selection  0:avs update 1:volt update 2:volt reg val update
 * @volt_offset: voltage offset
 * @profile_id: profile id to be updated
 * @volt_reg_val: voltage register value
 */
struct dpu_update_profile_table_info {
	struct avs_val_info avs_val_info;
	uint32_t update_mode_sel;
	int32_t volt_offset;
	uint32_t profile_id;
	uint32_t volt_reg_val;
};

enum DVFS_PROFILE_TABLE {
	DVFS_PROFILE_055_LOW = 0,
	DVFS_PROFILE_055_MID,
	DVFS_PROFILE_055,
	DVFS_PROFILE_060_LOW,
	DVFS_PROFILE_060,
	DVFS_PROFILE_065,
	DVFS_PROFILE_075,
	DVFS_PROFILE_080,
	DVFS_PROFILE_080_LOW_TEMP,
	DVFS_PROFILE_MAX_NUM,
};

/**
 * dpu_hw_media1_dvfs_init - dpu media1 dvfs init
 * @profile: boot up profile id
 * @volt: boot up volt value (mv), only used for AVS
 */
void dpu_hw_media1_dvfs_init(int profile, int volt);

/**
 * dpu_hw_media1_dvfs_deinit - dpu media1 dvfs deinit
 *
 */
void dpu_hw_media1_dvfs_deinit(void);

/**
 * dpu_hw_media1_dvfs_enable - enable dpu media1 dvfs
 *
 * Returns: 0 success, others failed
 */
int dpu_hw_media1_dvfs_enable(void);

/**
 * dpu_hw_media1_dvfs_disable - disable dpu media1 dvfs
 *
 * Returns: 0 success, others failed
 */
int dpu_hw_media1_dvfs_disable(void);

/**
 * dpu_hw_media1_dvfs_base_profile_update - update dpu media1 dvfs profile
 * @profile: the profile id
 *
 * Returns: 0 success, others failed
 */
int dpu_hw_media1_dvfs_base_profile_update(int profile);

/**
 * dpu_hw_media1_dvfs_idle_profile_update - update idle profile based on frame rate
 * @profile: the profile id
 *
 */
void dpu_hw_media1_dvfs_idle_profile_update(int profile);

/**
 * dpu_hw_media1_dvfs_profile_set - set dpu media1 dvfs profile
 * @profile: the profile id
 *
 */
void dpu_hw_media1_dvfs_profile_set(int profile);

/**
 * dpu_hw_media1_dvfs_volt_dump - dump dvfs volt value
 * @cnt: dump cnt
 *
 */
void dpu_hw_media1_dvfs_volt_dump(int cnt);

/**
 * dpu_hw_media1_dvfs_timeout_handler - handle dvfs timeout
 *
 */
void dpu_hw_media1_dvfs_timeout_handler(void);

/**
 * dpu_hw_media1_dvfs_profile_table_update - update dpu media1 dvfs profile table
 * @update_profile_table_info: update profile table info
 */
void dpu_hw_media1_dvfs_profile_table_update(struct dpu_update_profile_table_info *update_profile_table_info);

/**
 * dpu_hw_media1_dvfs_avs_val_get - get avs val
 * @avs_val_info: avs val info
 */
void dpu_hw_media1_dvfs_avs_val_get(struct avs_val_info *avs_val_info);

/**
 * dpu_hw_media1_dvfs_get_volt_info - get voltage info
 * @profile: dvfs profile
 * @volt_val: voltage value
 * @reg_val: register value
 */
void dpu_hw_media1_dvfs_get_volt_info(uint32_t profile, uint32_t *volt_val, uint32_t *reg_val);

/**
 * dpu_hw_media1_dvfs_profile_table_show - show dpu media1 dvfs profile table
 */
void dpu_hw_media1_dvfs_profile_table_show(void);

/**
 * dpu_hw_dvfs_set_lock_volt - set lock voltage state
 * @lock: true to lock, false to unlock
 */
void dpu_hw_dvfs_set_lock_volt(bool lock);

#endif /* _DPU_HW_DVFS_OPS_H_ */