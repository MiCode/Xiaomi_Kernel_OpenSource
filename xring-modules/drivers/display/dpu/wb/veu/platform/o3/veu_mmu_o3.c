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

#include <soc/xring/xring_smmu_wrapper.h>
#include <dt-bindings/xring/platform-specific/display/display_hvc.h>
#include <dt-bindings/xring/common/pkvm_hvc/hvc_id.h>
#include "dpu_platform_reg_info.h"
#include "veu_wb_core.h"
#include "wb_log.h"
#include "veu_hw_config.h"
#include "dpu_scene_ctl.h"
#include "veu_sys_top.h"
#include "dpu_mmu_top.h"
#include "dpu_osal.h"
#include "dksm_mem_pool.h"

#include "hw_reg/veu_reg_common.h"
#include "veu_hw_base_addr_o3.h"

/* MMU related definitions */
enum veu_smmu_mode {
	VEU_SMMU_MODE_TBU_BYPASS = 0,
	VEU_SMMU_MODE_GLOBAL_BYPASS = 1,
	VEU_SMMU_MODE_ENABLE = 2,
};

enum veu_smmu_sid_table {
	VEU_BYPASS_SID = 0x3,
	VEU_RDMA_SID = 0x15,
	VEU_WDMA_SID = 0x16,
	VEU_RDMA_DRM_SID = 0x3d,
	VEU_WDMA_DRM_SID = 0x3e,
};

struct mmu_top_param {
	bool dmmu_en;
	enum veu_smmu_mode smmu_en_mode;
};

#ifdef CONFIG_DPU_VEU_SMMU_ENABLE
int g_wb_smmu_enable = 1;
static bool g_smmu_on;
#endif

static struct dpu_hw_blk_reg_map g_veu_hw;
static struct dpu_hw_blk_reg_map g_media1_sys_ctrl_hw;

static void get_reg_base(void)
{
	struct dpu_hw_blk_reg_map *hw_blk = NULL;

	hw_blk = &g_veu_hw;
	hw_blk->paddr = VEU_BASE_ADDR;
	hw_blk->size = VEU_BASE_SIZE;
	REG_MAP(hw_blk->vaddr, hw_blk->paddr, hw_blk->size);

	hw_blk = &g_media1_sys_ctrl_hw;
	hw_blk->paddr = MEDIA1_SYS_CTRL_BASE;
	hw_blk->size = MEDIA1_SYS_CTRL_SIZE;
	REG_MAP(hw_blk->vaddr, hw_blk->paddr, hw_blk->size);
}

static void put_reg_base(void)
{
	REG_UNMAP(g_veu_hw.vaddr);
	REG_UNMAP(g_media1_sys_ctrl_hw.vaddr);
}

static void veu_hw_smmu_tbu_bypass(struct veu_data *priv)
{
	/* stash_dmac0_aw_en = 0 */
	wb_outp32(priv, MMU_TOP + DPU_MMU_TOP_STASH_AW_BUS_CFG_0, 0x40);
	/* stash_dmac1_aw_en = 0 */
	wb_outp32(priv, MMU_TOP + DPU_MMU_TOP_STASH_AW_BUS_CFG_1, 0x40);
	/* stash_dmac2_aw_en = 0 */
	wb_outp32(priv, MMU_TOP + DPU_MMU_TOP_STASH_AW_BUS_CFG_2, 0x40);
	/* sc_smmu_tbu_bypass_0 = 1 */
	wb_outp32(priv, MMU_TOP + DPU_MMU_TOP_SMMU_TBU_BYPASS0, 0x1);
	/* sc_smmu_tbu_push_bypass_0 = 1 */
	wb_outp32(priv, MMU_TOP + DPU_MMU_TOP_SMMU_TBU_PUSH_BYPASS0, 0x1);
	/* sc_smmu_tbu_bypass_1 = 1 */
	wb_outp32(priv, MMU_TOP + DPU_MMU_TOP_SMMU_TBU_BYPASS1, 0x1);
	/* sc_smmu_tbu_push_bypass_1 = 1 */
	wb_outp32(priv, MMU_TOP + DPU_MMU_TOP_SMMU_TBU_PUSH_BYPASS1, 0x1);
}

static void veu_hw_smmu_sid_config(void)
{
	display_el2_mod_call(get_display_driver_hvc(), FID_VEU_HVC_SID_CONFIG, 0, 0);
}

static void veu_hw_mmu_top_init(struct veu_data *priv, struct mmu_top_param *param)
{
	if (unlikely(param->smmu_en_mode == VEU_SMMU_MODE_TBU_BYPASS)) {
		get_reg_base();
		veu_hw_smmu_tbu_bypass(priv);
		put_reg_base();
	} else {
		veu_hw_smmu_sid_config();
	}
}

static void __maybe_unused veu_hw_smmu_irq_ctrl(bool enable)
{
	uint32_t value;

	get_reg_base();

	value = DPU_REG_READ_BARE(&g_veu_hw, VEU_INT_OFFSET + VEU_INT_VEU_FUNC_IRQ_INT_MASK);

	if (enable)
		value = value & (~BIT(VEU_INT_SMMU_TBU_RAS_INT_BIT));
	else
		value = value | BIT(VEU_INT_SMMU_TBU_RAS_INT_BIT);
	DPU_DEBUG("%s intr:%#x\n", enable ? "open" : "close", value);
	DPU_REG_WRITE_BARE(&g_veu_hw, VEU_INT_OFFSET + VEU_INT_VEU_FUNC_IRQ_INT_MASK, value);

	put_reg_base();
}

#ifdef CONFIG_DPU_VEU_SMMU_ENABLE

/**
 * veu_smmu_tbu_on - Power on SMMU TBU
 * @priv: VEU private data
 *
 * Returns: 0 on success, error code on failure
 */
static int veu_smmu_tbu_on(struct veu_data *priv)
{
	int ret;

	WB_DEBUG("SMMU TBU power on request");

	if (g_smmu_on) {
		WB_INFO("SMMU is already powered on");
		return 0;
	}

	ret = xring_smmu_tcu_ctrl(&priv->pdev->dev, XRING_SMMU_TCU_POWER_ON);
	if (ret) {
		WB_ERROR("SMMU TCU power on failed: %d", ret);
		return ret;
	}

	ret = xring_smmu_tbu_ctrl(&priv->pdev->dev, "veu_smmu_tbu", XRING_SMMU_TBU_POWER_ON);
	if (ret) {
		WB_ERROR("VEU SMMU TBU power on failed: %d", ret);
		xring_smmu_tcu_ctrl(&priv->pdev->dev, XRING_SMMU_TCU_POWER_OFF);
		return ret;
	}
	veu_hw_smmu_irq_ctrl(true);

	dksm_mem_pool_smmu_map(&priv->pdev->dev);

	g_smmu_on = true;
	WB_DEBUG("SMMU TBU powered on successfully");
	return 0;
}

/**
 * veu_smmu_tbu_off - Power off SMMU TBU
 * @priv: VEU private data
 *
 * Returns: 0 on success, error code on failure
 */
static int veu_smmu_tbu_off(struct veu_data *priv)
{
	int ret;

	WB_DEBUG("SMMU TBU power off request");

	if (!g_smmu_on) {
		WB_INFO("SMMU is already powered off");
		return 0;
	}

	ret = xring_smmu_tbu_ctrl(&priv->pdev->dev, "veu_smmu_tbu", XRING_SMMU_TBU_POWER_OFF);
	if (ret) {
		WB_ERROR("VEU SMMU TBU power off failed: %d", ret);
		return ret;
	}

	ret = xring_smmu_tcu_ctrl(&priv->pdev->dev, XRING_SMMU_TCU_POWER_OFF);
	if (ret) {
		WB_ERROR("SMMU TCU power off failed: %d", ret);
		return ret;
	}

	g_smmu_on = false;
	WB_DEBUG("SMMU TBU powered off successfully");
	return ret;
}
#endif

/**
 * veu_smmu_hw_init - Initialize SMMU hardware
 * @priv: VEU private data
 */
void veu_smmu_hw_init(struct veu_data *priv)
{
	struct mmu_top_param param = {0};

	WB_DEBUG("MMU hardware initialization started");

#ifdef CONFIG_DPU_VEU_SMMU_ENABLE
	if (g_wb_smmu_enable) {
		WB_DEBUG("SMMU enabled, powering on TBU");
		veu_smmu_tbu_on(priv);
	} else {
		WB_DEBUG("SMMU disabled, TBU bypass mode");
	}

	param.smmu_en_mode = g_wb_smmu_enable ? VEU_SMMU_MODE_ENABLE : VEU_SMMU_MODE_TBU_BYPASS;
#endif

	WB_DEBUG("SMMU control register set: mode=%d", param.smmu_en_mode);
	veu_hw_mmu_top_init(priv, &param);

	WB_DEBUG("MMU hardware initialization completed");
}

/**
 * veu_smmu_hw_deinit - Deinitialize MMU hardware
 * @priv: VEU private data
 */
void veu_smmu_hw_deinit(struct veu_data *priv)
{
	WB_DEBUG("MMU hardware deinitialization started");

#ifdef CONFIG_DPU_VEU_SMMU_ENABLE
	if (g_wb_smmu_enable) {
		WB_DEBUG("SMMU enabled, powering off TBU");
		veu_smmu_tbu_off(priv);
	}
#endif
	WB_DEBUG("MMU hardware deinitialization completed");
}


int veu_smmu_init(struct veu_data *priv)
{
#ifdef CONFIG_DPU_VEU_SMMU_ENABLE
	int ret;
	uint32_t sid;

	ret = xring_smmu_create_ste(&priv->pdev->dev, VEU_WDMA_SID, 0, XRING_SMMU_STE_ENABLE);
	if (ret) {
		WB_ERROR("sid:%d create ste failed\n", VEU_WDMA_SID);
		return ret;
	}
	WB_INFO("sid:%d create ste success\n", VEU_WDMA_SID);

	ret = xring_smmu_create_ste(&priv->pdev->dev, VEU_BYPASS_SID, 0, XRING_SMMU_STE_STREAM_BYPASS);
	if (ret) {
		WB_ERROR("sid:%d create stream bypass ste failed\n", VEU_BYPASS_SID);
		return ret;
	}

	for (sid = VEU_RDMA_DRM_SID; sid <= VEU_WDMA_DRM_SID; sid++) {
		ret = xring_smmu_create_ste(&priv->pdev->dev, sid, 0, XRING_SMMU_STE_ENABLE);
		if (ret) {
			WB_ERROR("drm sid:%d create ste failed\n", sid);
			return ret;
		}
		WB_INFO("drm sid:%d create ste success\n", sid);
	}
#endif
	WB_INFO("sid:%d create ste success\n", VEU_BYPASS_SID);

	return 0;
}
