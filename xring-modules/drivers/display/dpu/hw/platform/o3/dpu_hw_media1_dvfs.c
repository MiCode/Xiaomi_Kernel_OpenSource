// SPDX-License-Identifier: GPL-2.0-only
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

#include "dpu_hw_media1_dvfs.h"
#include "dpu_hw_dvfs_ops.h"

static void dpu_dvfs_ops_init(struct dpu_hw_dvfs_ops *ops)
{
	ops->dvfs_init = dpu_hw_media1_dvfs_init;
	ops->dvfs_deinit = dpu_hw_media1_dvfs_deinit;
	ops->dvfs_enable = dpu_hw_media1_dvfs_enable;
	ops->dvfs_disable = dpu_hw_media1_dvfs_disable;
	ops->base_profile_update = dpu_hw_media1_dvfs_base_profile_update;
	ops->idle_profile_update = dpu_hw_media1_dvfs_idle_profile_update;
	ops->volt_dump = dpu_hw_media1_dvfs_volt_dump;
	ops->timeout_handler = dpu_hw_media1_dvfs_timeout_handler;
	ops->profile_table_update = dpu_hw_media1_dvfs_profile_table_update;
	ops->get_avs_val = dpu_hw_media1_dvfs_avs_val_get;
	ops->get_volt_info = dpu_hw_media1_dvfs_get_volt_info;
	ops->show_profile_table = dpu_hw_media1_dvfs_profile_table_show;
	ops->set_lock_volt = dpu_hw_dvfs_set_lock_volt;
}

struct dpu_hw_dvfs *dpu_hw_dvfs_init(void)
{
	struct dpu_hw_dvfs *hw_dvfs;

	hw_dvfs = kzalloc(sizeof(*hw_dvfs), GFP_KERNEL);
	if (!hw_dvfs) {
		DPU_ERROR("invalid parameter\n");
		return ERR_PTR(-ENOMEM);
	}

	dpu_dvfs_ops_init(&hw_dvfs->ops);

	return hw_dvfs;
}

void dpu_hw_dvfs_deinit(struct dpu_hw_dvfs *hw_dvfs)
{
	if (!hw_dvfs) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	kfree(hw_dvfs);
	hw_dvfs = NULL;
}
