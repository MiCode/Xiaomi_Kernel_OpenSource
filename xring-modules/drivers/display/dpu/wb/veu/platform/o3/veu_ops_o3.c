// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2026 XiaoMi, Inc.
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

#include <dt-bindings/xring/platform-specific/display/display_hvc.h>
#include <dt-bindings/xring/common/pkvm_hvc/hvc_id.h>
#include <linux/interrupt.h>
#include <linux/workqueue.h>
#include <linux/bitops.h>

#include "ops/veu_ops_common.h"
#include "veu_hw_config.h"
#include "veu_hw_base_addr_o3.h"
#include "wb_log.h"
#include "veu_wb_core.h"
#include "dpu_hw_common.h"

#include "config/veu_config_common.h"
#include "hw_reg/veu_reg_common.h"

#define VEU_RDMA_INT_MASK_ENABLE_VALUE (~0x8040EA)
#define VEU_WB_CORE_INT_MASK_ENABLE_VALUE (~0xC07F)

struct dpu_hw_veu_config_wrap {
	struct dpu_hw_veu_sys_top_config top_sys;
	struct dpu_hw_ctl_top_config top_ctl;
	struct dpu_hw_scene_ctl_config scene_ctl;
};

static int veu_hw_scene_ctrl_config_start_o3(struct veu_data *priv)
{
	struct dpu_hw_veu_config_wrap config = {0};
	struct dpu_hw_ctl_top_config *ctl_top = &config.top_ctl;
	struct dpu_hw_scene_ctl_config *scene_ctl = &config.scene_ctl;
	int ret;

	ctl_top->func.wb0_sel.reg.wb0_sel_id = 1;
	ctl_top->func.cfg_rdy_both.reg.both0_cfg_rdy = 1;

	scene_ctl->func.module_en.reg.nml_rch_en = 1;
	scene_ctl->func.wb_dscw_en.reg.nml_wb_en = 1;
	scene_ctl->func.updt_en.val = 1;

	ret = veu_hw_scene_ctl_func_set(priv, scene_ctl);
	if (ret)
		return ret;

	return veu_hw_ctl_top_func_set(priv, ctl_top);
}

static int veu_hw_init_o3(struct veu_data *priv)
{
	veu_hw_init(priv);
	return 0;
}

static void veu_rdma_path_dbg_irq_enable(struct veu_data *priv, bool enable)
{
	uint32_t value;

	/* unmask below error irq:
	 * [1] tbu_size_err
	 * [3] mmu_rdma_resp_err
	 * [5] rdma resp err
	 * [6] rdma memory conflict error
	 * [7] rdma memory size error
	 * [14] left layer afbc decode error
	 * [23] sw_mem_size_error
	 */

	if (enable) {
		value = VEU_RDMA_INT_MASK_ENABLE_VALUE;
		wb_outp32(priv, VEU_REG_RDMA_PATH(&veu_reg_o3) + 0x248, value);
	} else {
		value = 0xFFFFFFFF;
		wb_outp32(priv, VEU_REG_RDMA_PATH(&veu_reg_o3) + 0x248, value);
		wb_outp32(priv, VEU_REG_RDMA_PATH(&veu_reg_o3) + 0x240, value);
	}
}

static void veu_wb_core_dbg_irq_enable(struct veu_data *priv, bool enable)
{
	uint32_t value;

	/* unmask below error irq:
	 * [0] wb_rot_fbc16x16_err
	 * [1] wb_base_addr_16a_err
	 * [2] wb_ltopxy_align_err
	 * [3] wb_yuv_2align_err
	 * [4] wb_outsize_sub_gt_ori
	 * [5] wb_cvt_a_err
	 * [6] wb_s2t_mem_err
	 * [14] wb_wb_in_pnum_err
	 * [15] wb_dct_out_pnum_err
	 */

	if (enable) {
		value = VEU_WB_CORE_INT_MASK_ENABLE_VALUE;
		wb_outp32(priv, VEU_REG_WB_CORE(&veu_reg_o3) + 0xb8, value);
	} else {
		value = 0xFFFFFFFF;
		wb_outp32(priv, VEU_REG_WB_CORE(&veu_reg_o3) + 0xb8, value);
		wb_outp32(priv, VEU_REG_WB_CORE(&veu_reg_o3) + 0xb0, value);
	}
}

static void veu_dbg_irq_enable_o3(struct veu_data *priv, bool enable)
{
	veu_rdma_path_dbg_irq_enable(priv, enable);
	veu_wb_core_dbg_irq_enable(priv, enable);
	priv->dbg_irq_enable = enable;
}

static void veu_dbg_irq_hw_disable_o3(struct veu_data *priv)
{
	WB_DEBUG("Disabling interrupts");
	veu_dbg_irq_enable_o3(priv, false);
	wb_outp32(priv, VEU_REG_INT(&veu_reg_o3) + VEU_DBG_IRQ_MASK, 0x0);
}

static void veu_dbg_irq_hw_enable_o3(struct veu_data *priv)
{
	WB_DEBUG("Enabling debug interrupts");
	veu_dbg_irq_enable_o3(priv, true);
	wb_outp32(priv, VEU_REG_INT(&veu_reg_o3) + VEU_DBG_IRQ_MASK, VEU_DBG_IRQ_UNMASK);
}

static void veu_irq_hw_disable_o3(struct veu_data *priv)
{
	WB_DEBUG("Disabling interrupts");
	wb_outp32(priv, VEU_REG_INT(&veu_reg_o3) + VEU_FUNC_IRQ_MASK, 0x0);
	wb_outp32(priv, VEU_REG_INT(&veu_reg_o3) + VEU_FUNC_IRQ_RAW, 0xFFFFFFFF);
	veu_dbg_irq_enable_o3(priv, false);
	wb_outp32(priv, VEU_REG_INT(&veu_reg_o3) + VEU_DBG_IRQ_MASK, 0x0);
}

static void veu_irq_hw_enable_o3(struct veu_data *priv)
{
	WB_DEBUG("Enabling interrupts");
	wb_outp32(priv, VEU_REG_INT(&veu_reg_o3) + VEU_FUNC_IRQ_MASK, 0xFFFFFFFF);
	wb_outp32(priv, VEU_REG_INT(&veu_reg_o3) + VEU_FUNC_IRQ_RAW, 0xFFFFFFFF);
	wb_outp32(priv, VEU_REG_INT(&veu_reg_o3) + VEU_FUNC_IRQ_MASK, VEU_IRQ_WB_DONE_UNMASK);
	wb_outp32(priv, VEU_REG_INT(&veu_reg_o3) + VEU_DBG_IRQ_MASK, 0xFFFFFFFF);
	veu_dbg_irq_enable_o3(priv, true);
	wb_outp32(priv, VEU_REG_INT(&veu_reg_o3) + VEU_DBG_IRQ_MASK, VEU_DBG_IRQ_UNMASK);
}

static void veu_rdma_path_dbg_int_handler(struct veu_data *priv, uint32_t value)
{
	if (value & BIT(1))
		WB_WARN("tlb size err");

	if (value & BIT(3))
		WB_WARN("mmu rdma resp err");

	if (value & BIT(5))
		WB_WARN("rdma resp err");

	if (value & BIT(6))
		WB_WARN("memory conflict err");

	if (value & BIT(7))
		WB_WARN("rdma memory size err");

	if (value & BIT(14))
		WB_WARN("left layer afbc decode err");

	if (value & BIT(23))
		WB_WARN("sw mem size err");
}

static void veu_wb_core_dbg_int_handler(struct veu_data *priv, uint32_t value)
{
	if (value & BIT(0))
		WB_WARN("wb rot & fbc & ~16x16");

	if (value & BIT(1))
		WB_WARN("fbc mode base addr not 16align");

	if (value & BIT(2))
		WB_WARN("violate subframe ltopx/y align");

	if (value & BIT(3))
		WB_WARN("violate crop width 2align when YUV");

	if (value & BIT(4))
		WB_WARN("over max frame width/height");

	if (value & BIT(5))
		WB_WARN("convert alpha err");

	if (value & BIT(6))
		WB_WARN("s2t mem err");

	if (value & BIT(14))
		WB_WARN("in pnum err");

	if (value & BIT(15))
		WB_WARN("dat cvt out pnum err");
}

static void veu_dbg_isr_mmu_tbu_dump(struct veu_data *priv)
{
	uint32_t val_low, val_high;
	u64 now;

	if (!priv || !priv->is_power_on) {
		WB_INFO("veu powered off, skip smmu fault capture");
		return;
	}

	now = ktime_get_real_ns();
	if (priv->fault_ts && (now - priv->fault_ts) < 10ULL * NSEC_PER_SEC) {
		WB_INFO("veu smmu dump throttled, skip");
		priv->fault_ts = now;
		return;
	}

	priv->fault_ts = now;
	priv->fault_frame_no = (u64)READ_ONCE(priv->cmdlist_frame_id) & 0xFFFFFFFF;

	val_low = wb_inp32(priv, VEU_REG_RDMA_TBU(&veu_reg_o3) + 0x70);
	val_high = wb_inp32(priv, VEU_REG_RDMA_TBU(&veu_reg_o3) + 0x74);
	priv->fault_tlb_pa[0] = ((uint64_t)val_high << 32) | val_low;

	val_low = wb_inp32(priv, VEU_REG_WDMA_TBU(&veu_reg_o3) + 0x70);
	val_high = wb_inp32(priv, VEU_REG_WDMA_TBU(&veu_reg_o3) + 0x74);
	priv->fault_tlb_pa[1] = ((uint64_t)val_high << 32) | val_low;

	queue_work(system_wq, &priv->mmu_dump_work);
}

static irqreturn_t veu_dbg_isr_handler_o3(int irq, void *ptr)
{
	struct veu_data *priv = to_veu_data((struct wb_irq_info *)ptr);
	uint32_t isr;

	wb_check_and_return(!priv, IRQ_NONE, "VEU device is null");

	if (irq != priv->irq_info.irq_id) {
		WB_WARN("IRQ mismatch: expected %d, got %d", priv->irq_info.irq_id, irq);
		return IRQ_NONE;
	}

	if (priv->dbg_irq_enable) {
		isr = wb_inp32(priv, VEU_REG_RDMA_PATH(&veu_reg_o3) + 0x24c);
		if (isr) {
			WB_INFO("Rdma path dbg irq status register: 0x%08x", isr);
			veu_rdma_path_dbg_int_handler(priv, isr);
		}

		wb_outp32(priv, VEU_REG_RDMA_PATH(&veu_reg_o3) + 0x240, isr);

		isr = wb_inp32(priv, VEU_REG_WB_CORE(&veu_reg_o3) + 0xbc);
		if (isr) {
			WB_INFO("Wb core dbg irq status register: 0x%08x", isr);
			veu_wb_core_dbg_int_handler(priv, isr);
		}

		wb_outp32(priv, VEU_REG_WB_CORE(&veu_reg_o3) + 0xb0, isr);

		veu_dbg_isr_mmu_tbu_dump(priv);

		veu_dbg_irq_enable_o3(priv, false);
	}

	return IRQ_HANDLED;
}

static irqreturn_t veu_isr_handler_o3(int irq, void *ptr)
{
	struct veu_data *priv = to_veu_data((struct wb_irq_info *)ptr);
	uint32_t isr;

	wb_check_and_return(!priv, IRQ_NONE, "VEU device is null");

	if (irq != priv->irq_info.irq_id) {
		WB_WARN("IRQ mismatch: expected %d, got %d", priv->irq_info.irq_id, irq);
		return IRQ_NONE;
	}

	isr = wb_inp32(priv, VEU_REG_INT(&veu_reg_o3) + VEU_FUNC_IRQ_STATUS);
	WB_DEBUG("Interrupt status register: 0x%08x", isr);

	wb_outp32(priv, VEU_REG_INT(&veu_reg_o3) + VEU_FUNC_IRQ_RAW, isr);

	if (isr & BIT_CTL_WB_FRM_DONE) {
		priv->irq_info.frm_done_flag = 1;
		wake_up_interruptible_all(&priv->irq_info.frm_done_wq);
		WB_DEBUG("Frame done flag set, wait queue woken");
	}

	veu_dbg_isr_handler_o3(irq, ptr);

	return IRQ_HANDLED;
}

static void veu_hw_drm_sid_set(struct veu_data *priv,
		bool drm_enable)
{
	enum protected_status drm_enable_status = HOLD;

	if (drm_enable) {
		drm_enable_status = SWITCH_ON;
		priv->drm_enable = true;
	} else if (priv->drm_enable) {
		drm_enable_status = SWITCH_OFF;
		priv->drm_enable = false;
	}

	if (drm_enable_status == HOLD)
		return;

	display_el2_mod_call(get_display_driver_hvc(), FID_VEU_HVC_SID_CONFIG, drm_enable_status);
}

static bool veu_irq_hw_check_o3(struct veu_data *priv)
{
	uint32_t value;

	value = wb_inp32(priv, VEU_REG_INT(&veu_reg_o3) + VEU_FUNC_IRQ_RAW);
	wb_outp32(priv, VEU_REG_INT(&veu_reg_o3) + VEU_FUNC_IRQ_RAW, value);

	if (value & BIT_CTL_WB_FRM_DONE)
		return true;
	else
		return false;
}

const struct veu_ops veu_ops_o3 = {
	.hw_init = veu_hw_init_o3,
	.hw_scene_ctrl_start = veu_hw_scene_ctrl_config_start_o3,
	.hw_smmu_init = veu_smmu_hw_init,
	.hw_smmu_deinit = veu_smmu_hw_deinit,
	.irq_hw_disable = veu_irq_hw_disable_o3,
	.irq_hw_enable = veu_irq_hw_enable_o3,
	.dbg_irq_hw_disable = veu_dbg_irq_hw_disable_o3,
	.dbg_irq_hw_enable = veu_dbg_irq_hw_enable_o3,
	.irq_hw_handler = veu_isr_handler_o3,
	.dbg_irq_hw_handler = veu_dbg_isr_handler_o3,
	.irq_hw_check = veu_irq_hw_check_o3,
	.poweron_prepare = NULL,
	.poweroff_finish = NULL,
	.drm_sid_set = veu_hw_drm_sid_set,
};
