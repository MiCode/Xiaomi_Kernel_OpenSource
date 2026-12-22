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

#ifndef _DPU_HW_DVFS_H_
#define _DPU_HW_DVFS_H_

#include <linux/mutex.h>
#include <linux/kthread.h>
#include <drm/drm_atomic.h>

#include "dsi_tmg_hw.h"
#include "dpu_hw_power_ops.h"
#include "dpu_hw_dvfs_ops.h"
#include "dpu_intr_core.h"
#include "dpu_cap.h"

struct dpu_kms;
struct dpu_irq_handler;

#define DPU_HW_DVFS_TRY_AGAIN_DELAY                      1000
#define DPU_HW_DVFS_MAX_ALLOWED_FAILED_TIMES             5

enum {
	DPU_HW_DVFS_ENABLED,
	DPU_HW_DVFS_DISABLED,
};

/**
 * dpu_hw_dvfs_mgr - dpu hw dvfs manager
 * @dpu_kms: the dpu kms pointer
 * @avs_codes: the avs codes for hw dvfs
 * @status: current hw dvfs status
 * @dvfs_mutex: hw dvfs mutex to protect vote count
 * @hw_dvfs_irq: interrupt handle for hw dvfs IRQ
 * @vote_counter: current hw dvfs vote counter
 * @fail_counter: the hw dvfs module failed counter
 * @curr_profile: the current profile id which hdc module worked at
 * @supporter_cnt: number of supporter crtcs currently registered
 * @crtc_slot: supporter crtc pointers indexed by drm_crtc_index
 * @owner_crtc: the unique supporter crtc when hw dvfs is enabled
 * @hw_dvfs_work: used to do hw dvfs worked abnormal business
 * @platform_ops: the platform ops of dpu hw dvfs
 */
struct dpu_hw_dvfs_mgr {
	struct dpu_kms *dpu_kms;

	u8 avs_codes[DPU_PROFILE_MAX_NUM];
	u32 status;
	struct mutex dvfs_mutex;

	struct dpu_irq_handle *hw_dvfs_irq;

	int vote_counter;
	u64 fail_counter;
	bool reenable_on_finish;

	int curr_profile;

	int supporter_cnt;
	struct drm_crtc *crtc_slot[MAX_CRTC_COUNT];
	struct drm_crtc *owner_crtc;

	struct kthread_work hw_dvfs_work;

	struct dpu_hw_dvfs_platform_ops *platform_ops;
};

/**
 * dpu_hw_dvfs_platform_ops - the dpu dvfs platform's ops
 */
struct dpu_hw_dvfs_platform_ops {
	void (*init)(int profile);
	void (*deinit)(void);
	void (*enable)(struct dpu_hw_dvfs_mgr *dvfs_mgr);
	int (*disable)(struct dpu_hw_dvfs_mgr *dvfs_mgr);
	int (*base_profile_update)(u32 profile_id);
	void (*idle_profile_update)(u32 profile_id);
	void (*intr_register)(struct dpu_hw_dvfs_mgr *dvfs_mgr);
	void (*intr_enable)(struct dpu_hw_dvfs_mgr *dvfs_mgr, bool enable);
	void (*profile_table_update)(struct dpu_update_profile_table_info *update_profile_table_info);
	void (*get_avs_val)(struct avs_val_info *avs_val_info);
	void (*get_volt_info)(uint32_t profile, uint32_t *volt_val, uint32_t *reg_val);
	void (*show_profile_table)(void);
	void (*set_lock_volt)(bool lock);
	void (*dvfs_status_dump)(struct dpu_hw_dvfs_mgr *mgr, int cnt);
};

/**
 * dpu_hw_dvfs_platform_ops_init - init the platform ops of dpu hw dvfs
 * @dvfs_mgr: hw dvfs mgr pointer
 */
int dpu_hw_dvfs_platform_ops_init(struct dpu_hw_dvfs_mgr *dvfs_mgr);

/**
 * dpu_hw_dvfs_platform_ops_deinit - deinit the platform ops of dpu hw dvfs
 * @dvfs_mgr: hw dvfs mgr pointer
 */
void dpu_hw_dvfs_platform_ops_deinit(struct dpu_hw_dvfs_mgr *dvfs_mgr);

/**
 * dpu_hw_dvfs_debugfs_register - register dvfs debugfs
 * @kms: pointer of dpu_kms
 * @debug_root: pointer of dentry
 */
void dpu_hw_dvfs_debugfs_register(struct dpu_kms *kms,
		struct dentry *debug_root);

/**
 * dpu_hw_dvfs_vote - vote hw dvfs enable or disable
 * @enable: enable or disable hw dvfs
 */
int dpu_hw_dvfs_vote(bool enable);

/**
 * dpu_hw_dvfs_base_profile_update - update dpu media1 dvfs profile
 * @dvfs_mgr: hw dvfs mgr pointer
 * @profile_id: the profile id
 *
 * Returns: 0 success, others failed
 */
int dpu_hw_dvfs_base_profile_update(struct dpu_hw_dvfs_mgr *dvfs_mgr, u32 profile_id);

/**
 * dpu_hw_dvfs_idle_profile_update - update dpu media1 dvfs idle profile
 * @dvfs_mgr: hw dvfs mgr pointer
 * @profile_id: the profile id
 *
 */
void dpu_hw_dvfs_idle_profile_update(struct dpu_hw_dvfs_mgr *dvfs_mgr, u32 profile_id);

/**
 * dpu_hw_dvfs_enable - vote hw dvfs enable
 * @dvfs_mgr: hw dvfs mgr pointer
 */
void dpu_hw_dvfs_enable(struct dpu_hw_dvfs_mgr *dvfs_mgr);

/**
 * dpu_hw_dvfs_supporter_register - register a supporter crtc when it is about
 *     to become active. Called from PREPARE + need_enable_crtc path.
 */
void dpu_hw_dvfs_supporter_register(struct dpu_hw_dvfs_mgr *dvfs_mgr,
		struct drm_crtc *crtc);

/**
 * dpu_hw_dvfs_supporter_unregister - unregister a supporter crtc when it has
 *     stopped working. Called from FINISH + need_disable_crtc path.
 */
void dpu_hw_dvfs_supporter_unregister(struct dpu_hw_dvfs_mgr *dvfs_mgr,
		struct drm_crtc *crtc);

/**
 * dpu_hw_dvfs_disable - vote hw dvfs disable
 * @dvfs_mgr: hw dvfs mgr pointer
 */
void dpu_hw_dvfs_disable(struct dpu_hw_dvfs_mgr *dvfs_mgr);

void dpu_hw_dvfs_reenable_if_needed(struct dpu_hw_dvfs_mgr *dvfs_mgr);

/**
 * dpu_hw_dvfs_mgr_clk_init - do hw dvfs mgr clk init
 * @dvfs_mgr: hw dvfs mgr pointer
 * @profile: the boot up profile id
 */
void dpu_hw_dvfs_mgr_clk_init(struct dpu_hw_dvfs_mgr *dvfs_mgr, int profile);

/**
 * dpu_hw_dvfs_mgr_clk_deinit - do hw dvfs mgr clk deinit
 * @dvfs_mgr: hw dvfs mgr pointer
 */
void dpu_hw_dvfs_mgr_clk_deinit(struct dpu_hw_dvfs_mgr *dvfs_mgr);

/**
 * dpu_hw_dvfs_mgr_init - do hw dvfs mgr init
 * @dvfs_mgr: hw dvfs mgr pointer
 * @dpu_kms: the dpu kms pointer
 *
 * Returns: 0 success, others failed
 */
int dpu_hw_dvfs_mgr_init(struct dpu_hw_dvfs_mgr *dvfs_mgr,
		struct dpu_kms *dpu_kms);

/**
 * dpu_hw_dvfs_mgr_deinit - do hw dvfs mgr deinit
 * @dvfs_mgr: hw dvfs mgr pointer
 */
void dpu_hw_dvfs_mgr_deinit(struct dpu_hw_dvfs_mgr *dvfs_mgr);

#endif /* _DPU_HW_DVFS_H_ */
