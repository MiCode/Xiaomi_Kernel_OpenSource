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

#include "dpu_kms.h"
#include "dpu_cmdlist.h"
#include "dpu_wfd.h"
#include "dpu_stripe.h"
#include "dpu_power_helper.h"
#include "dpu_cont_display.h"
#include "dpu_virt_pipe_o3.h"
#include "dpu_smmu.h"
#include "dpu_idle_helper.h"
#include "dpu_exception.h"
#include "dpu_dscw.h"
#include "dpu_sec_drm.h"

static void dpu_cmdlist_module_prepare(struct dpu_kms_module_param *param)
{
	struct dpu_virt_pipeline *virt_pipeline = param->virt_pipe;
	struct dpu_hw_scene_ctl *hw_scene_ctl;

	hw_scene_ctl = virt_pipeline->hw_scene_ctl;

	if (hw_scene_ctl)
		dpu_cmdlist_prepare(param);
}

static void dpu_cmdlist_module_commit(struct dpu_kms_module_param *param)
{
	struct dpu_virt_pipeline *virt_pipe = param->virt_pipe;
	struct dpu_hw_scene_ctl *hw_scene_ctl;

	hw_scene_ctl = virt_pipe->hw_scene_ctl;
	if (hw_scene_ctl)
		dpu_cmdlist_commit(param);
}

static void dpu_kms_post_cb_commit(struct dpu_kms_module_param *param)
{
	struct dpu_kms *dpu_kms;

	dpu_kms = param->virt_pipe->dpu_kms;
	dpu_kms_pipe_commit(&dpu_kms->post_commit_cb_list,
			param->state,
			param->new_state);
}

static void dpu_kms_writeback_commit(struct dpu_kms_module_param *param)
{
	if (!param->virt_pipe->is_wb_connector)
		return;

	dpu_wb_commit(param->state);

	if (param->virt_pipe->is_offline) {
		dpu_stripe_commit(param->state);
		dpu_wfd_notify_event(XPLAYER_EVENT_FRAME_BEGIN);
	}
}

/* keep the order as required */
static struct dpu_kms_module _dpu_kms_modules_prepare[] = {
	DPU_KMS_MODULE_ENTRY(dpu_virt_pipe_update_info, DPU_KMS_STAGE_PREPARE),
	DPU_KMS_MODULE_ENTRY(dpu_sec_protect_drm_prepare, DPU_KMS_STAGE_PREPARE),
	DPU_KMS_MODULE_ENTRY(dpu_power_prepare, DPU_KMS_STAGE_PREPARE),
	DPU_KMS_MODULE_ENTRY(dpu_idle_prepare, DPU_KMS_STAGE_PREPARE),
	DPU_KMS_MODULE_ENTRY(dpu_hw_ulps_disable, DPU_KMS_STAGE_PREPARE),
	DPU_KMS_MODULE_ENTRY(dpu_cmdlist_module_prepare, DPU_KMS_STAGE_PREPARE),
	DPU_KMS_MODULE_ENTRY(dpu_core_perf_prepare, DPU_KMS_STAGE_PREPARE),
	DPU_KMS_MODULE_ENTRY(dpu_virt_pipe_prepare, DPU_KMS_STAGE_PREPARE),
	DPU_KMS_MODULE_ENTRY(dpu_dscw_prepare, DPU_KMS_STAGE_PREPARE),
};

static struct dpu_kms_module _dpu_kms_modules_commit[] = {
	DPU_KMS_MODULE_ENTRY(dpu_kms_post_cb_commit, DPU_KMS_STAGE_COMMIT),
	DPU_KMS_MODULE_ENTRY(dpu_kms_writeback_commit, DPU_KMS_STAGE_COMMIT),
	DPU_KMS_MODULE_ENTRY(dpu_cont_display_res_release, DPU_KMS_STAGE_COMMIT),
	DPU_KMS_MODULE_ENTRY(dpu_virt_pipe_commit, DPU_KMS_STAGE_COMMIT),
	DPU_KMS_MODULE_ENTRY(dpu_core_perf_commit, DPU_KMS_STAGE_COMMIT),

	/* note that the following process is generally the final action in commit */
	DPU_KMS_MODULE_ENTRY(dpu_virt_pipe_update_info_late, DPU_KMS_STAGE_COMMIT),
	DPU_KMS_MODULE_ENTRY(dpu_cmdlist_module_commit, DPU_KMS_STAGE_COMMIT),
	DPU_KMS_MODULE_ENTRY(dsi_cmd_send_lock_for_cmdlist, DPU_KMS_STAGE_COMMIT),
	DPU_KMS_MODULE_ENTRY(dpu_virt_pipe_trigger, DPU_KMS_STAGE_COMMIT),
};

static struct dpu_kms_module _dpu_kms_modules_finish[] = {
	DPU_KMS_MODULE_ENTRY(dsi_cmd_send_unlock_for_cmdlist, DPU_KMS_STAGE_FINISH),
	DPU_KMS_MODULE_ENTRY(dsi_connector_finish, DPU_KMS_STAGE_FINISH),
	DPU_KMS_MODULE_ENTRY(dpu_virt_pipe_finish, DPU_KMS_STAGE_FINISH),
	DPU_KMS_MODULE_ENTRY(dpu_core_perf_finish, DPU_KMS_STAGE_FINISH),
	DPU_KMS_MODULE_ENTRY(dpu_power_finish, DPU_KMS_STAGE_FINISH),
	DPU_KMS_MODULE_ENTRY(dpu_idle_finish, DPU_KMS_STAGE_FINISH),
};

static int dpu_kms_register_modules(struct dpu_kms *dpu_kms)
{
	int i, ret;

	/* 1, register prepare stage */
	for (i = 0; i < ARRAY_SIZE(_dpu_kms_modules_prepare); i++) {
		ret = dpu_kms_register_module(dpu_kms, &_dpu_kms_modules_prepare[i]);
		if (ret) {
			DPU_ERROR("failed to register prepare modules\n");
			return ret;
		}
	}

	/* 2, register commit stage */
	for (i = 0; i < ARRAY_SIZE(_dpu_kms_modules_commit); i++) {
		ret = dpu_kms_register_module(dpu_kms, &_dpu_kms_modules_commit[i]);
		if (ret) {
			DPU_ERROR("failed to register commit modules\n");
			return ret;
		}
	}

	/* 3, register finish stage */
	for (i = 0; i < ARRAY_SIZE(_dpu_kms_modules_finish); i++) {
		ret = dpu_kms_register_module(dpu_kms, &_dpu_kms_modules_finish[i]);
		if (ret) {
			DPU_ERROR("failed to register finish modules\n");
			return ret;
		}
	}

	return 0;
}

static int dpu_kms_sw_init_o3(struct dpu_kms *dpu_kms)
{
	dpu_smmu_mgr_init(dpu_kms);
	dpu_kms_register_modules(dpu_kms);

	return 0;
};

static void dpu_kms_sw_deinit_o3(struct dpu_kms *dpu_kms)
{
	dpu_kms_unregister_modules(dpu_kms);
}

static struct dpu_kms_platform_ops platform_ops_o3 = {
	.sw_init = dpu_kms_sw_init_o3,
	.sw_deinit = dpu_kms_sw_deinit_o3,
};

void dpu_kms_register_platform_ops(struct dpu_kms *dpu_kms)
{
	if (!dpu_kms) {
		DPU_ERROR("dpu_kms is null\n");
		return;
	}

	dpu_kms->platform_ops = &platform_ops_o3;
}
