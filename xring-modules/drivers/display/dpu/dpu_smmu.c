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

#include <soc/xring/xring_smmu_wrapper.h>
#ifdef CONFIG_DPU_VEU_SMMU_ENABLE
#include <dt-bindings/xring/platform-specific/display/display_hvc.h>
#include <dt-bindings/xring/common/pkvm_hvc/hvc_id.h>
#include "dpu_hw_rch.h"
#endif

#include "dpu_log.h"
#include "dpu_dbg.h"
#include "dpu_power_mgr.h"
#include "dpu_hw_mmu_top_ops.h"
#include "dpu_smmu.h"
#include "dpu_core_perf.h"

#ifdef CONFIG_DPU_VEU_SMMU_ENABLE
struct dpu_smmu_mgr_ctx {
	struct device *dev;
	struct dpu_hw_intr *hw_intr;
	bool inited;
};

static struct dpu_smmu_mgr_ctx g_smmu_ctx;

static char *get_smmu_tbu_name(enum dpu_smmu_type smmu_tbu_id)
{
	static char smmu_tbu_name[64];

	snprintf(smmu_tbu_name, sizeof(smmu_tbu_name), "dpu_smmu_tbu%d", smmu_tbu_id);

	return smmu_tbu_name;
}

static int dpu_smmu_tbu_on(u32 part_id)
{
	struct dpu_smmu_mgr_ctx *smmu_ctx = &g_smmu_ctx;
	int ret;
	int i;

	for (i = 0; i < DPU_SMMU_NUM; i++) {
		if (g_smmu_tbu_id[i] == part_id) {
			ret = xring_smmu_tbu_ctrl(smmu_ctx->dev, get_smmu_tbu_name(i), XRING_SMMU_TBU_POWER_ON);
			if (ret) {
				DPU_ERROR("smmu tbu:%d power on failed, ret=%d\n", i, ret);
				dump_mmu_top_status(part_id);
			} else {
				DPU_DEBUG("smmu tbu:%d power on succ\n", i);
			}
		}
	}

	return 0;
}

static int dpu_smmu_tbu_off(u32 part_id)
{
	struct dpu_smmu_mgr_ctx *smmu_ctx = &g_smmu_ctx;
	int ret;
	int i;

	for (i = 0; i < DPU_SMMU_NUM; i++) {
		if (g_smmu_tbu_id[i] == part_id) {
			ret = xring_smmu_tbu_ctrl(smmu_ctx->dev, get_smmu_tbu_name(i), XRING_SMMU_TBU_POWER_OFF);
			if (ret) {
				DPU_ERROR("smmu tbu:%d power off failed, ret=%d\n", i, ret);
				dump_mmu_top_status(part_id);
			} else {
				DPU_DEBUG("smmu tbu:%d power off succ\n", i);
			}
		}
	}

	return 0;
}

static int dpu_smmu_tcu_on(void)
{
	struct dpu_smmu_mgr_ctx *smmu_ctx = &g_smmu_ctx;
	int ret;

	ret = xring_smmu_tcu_ctrl(smmu_ctx->dev, XRING_SMMU_TCU_POWER_ON);
	if (ret) {
		DPU_ERROR("smmu tcu power on failed\n");
		dump_smmu_tcu_on_fail_regs();
		return ret;
	}
	DPU_DEBUG("smmu tcu power on succ\n");

	return ret;
}

static int dpu_smmu_tcu_off(void)
{
	struct dpu_smmu_mgr_ctx *smmu_ctx = &g_smmu_ctx;
	int ret;

	ret = xring_smmu_tcu_ctrl(smmu_ctx->dev, XRING_SMMU_TCU_POWER_OFF);
	if (ret) {
		DPU_ERROR("smmu tcu power off failed\n");
		return ret;
	}
	DPU_DEBUG("smmu tcu power off succ\n");

	return ret;
}

void dpu_smmu_hw_init(uint32_t part_id)
{
	struct mmu_top_param param = {0};
	uint32_t sid_type;

	param.dmmu_en = g_dpu_dmmu_enable;
	param.smmu_en_mode = g_dpu_smmu_enable_mode;
	dpu_hw_mmu_top_init(&param, part_id);
	if (part_id == DPU_PARTITION_0 &&
			g_dpu_smmu_enable_mode != DPU_SMMU_MODE_GLOBAL_BYPASS) {
		sid_type = (g_dpu_smmu_enable_mode == DPU_SMMU_MODE_STREAM_BYPASS)
				? 1 : 0;
		display_el2_mod_call(get_display_driver_hvc(), FID_DPU_HVC_SID_CONFIG, sid_type, 0);
		if (sid_type == 0)
			dpu_hw_rch_drm_status_reset_all();
	}

	dpu_hw_smmu_irq_ctrl(true);

	if (g_dpu_smmu_enable_mode != DPU_SMMU_MODE_TBU_BYPASS) {
		if (part_id == DPU_PARTITION_0)
			dpu_smmu_tcu_on();
		dpu_smmu_tbu_on(part_id);
	}
}

void dpu_smmu_hw_deinit(u32 part_id)
{
	if (g_dpu_smmu_enable_mode == DPU_SMMU_MODE_TBU_BYPASS)
		return;

	dpu_smmu_tbu_off(part_id);
	if (part_id == DPU_PARTITION_0)
		dpu_smmu_tcu_off();
}

static int dpu_smmu_ste_init(struct dpu_smmu_mgr_ctx *smmu_ctx)
{
	int ret;
	int sid;

	/**
	 * The STE (SID Translation Entry) for %DPU_SID_START% has been defined in the DTS.
	 * Note: Only one SID STE can be created per device using DTS.
	 * other sids can only create by xring_smmu_create_ste api.
	 */
	for (sid = DPU_SID_START + 1; sid <= DPU_SID_END; sid++) {
		ret = xring_smmu_create_ste(smmu_ctx->dev, sid, 0, XRING_SMMU_STE_ENABLE);
		if (ret) {
			DPU_ERROR("sid:%d create ste failed\n", sid);
			return ret;
		}
		DPU_DEBUG("sid:%d create ste success\n", sid);
	}

	for (sid = DPU_RDMA0_DRM_SID; sid <= DPU_DEMURA_DRM_SID; sid++) {
		ret = xring_smmu_create_ste(smmu_ctx->dev, sid, 0, XRING_SMMU_STE_ENABLE);
		if (ret) {
			DPU_ERROR("drm sid:%d create ste failed\n", sid);
			return ret;
		}
		DPU_DEBUG("drm sid:%d create ste success\n", sid);
	}

	ret = xring_smmu_create_ste(smmu_ctx->dev, DPU_BYPASS_SID, 0, XRING_SMMU_STE_STREAM_BYPASS);
	if (ret) {
		DPU_ERROR("sid:%d create stream bypass ste failed\n", sid);
		return ret;
	}
	return 0;
}

int dpu_smmu_mgr_init(struct dpu_kms *dpu_kms)
{
	struct dpu_smmu_mgr_ctx *smmu_ctx = &g_smmu_ctx;
	int ret;

	if (!dpu_kms) {
		DPU_ERROR("dpu_kms is null\n");
		return -EINVAL;
	}
	if (smmu_ctx->inited)
		return 0;

	smmu_ctx->dev = dpu_kms->drm_dev->dev;
	smmu_ctx->hw_intr = dpu_kms->virt_ctrl.intr_ctx->hw_intr;
	ret = dpu_smmu_ste_init(smmu_ctx);
	if (ret) {
		DPU_ERROR("dpu_smmu_ste_init failed\n");
		return ret;
	}

	smmu_ctx->inited = true;
	DPU_INFO("success\n");
	return 0;
}
#else
void dpu_smmu_hw_init(uint32_t part_id)
{
	struct mmu_top_param param = {0};

	param.dmmu_en = g_dpu_dmmu_enable;
	param.smmu_en_mode = g_dpu_smmu_enable_mode;
	dpu_hw_mmu_top_init(&param, part_id);
}

void dpu_smmu_hw_deinit(u32 part_id)
{
}

int dpu_smmu_mgr_init(struct dpu_kms *dpu_kms)
{
	return 0;
}
#endif
