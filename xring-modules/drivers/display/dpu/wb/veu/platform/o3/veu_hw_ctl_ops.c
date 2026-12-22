// SPDX-License-Identifier: GPL-2.0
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
#include "veu_wb_core.h"
#include "dpu_platform_reg_info.h"
#include "dpu_scene_ctl.h"
#include "wb_log.h"
#include "veu_hw_config.h"
#include "veu_sys_top.h"
#include "dpu_osal.h"

#include "hw_reg/veu_reg_common.h"
#include "veu_hw_base_addr_o3.h"

static struct dpu_hw_blk_reg_map g_media1_crg_hw;

int veu_hw_ctl_top_func_set(struct veu_data *priv,
		struct dpu_hw_ctl_top_config *core)
{
	struct dpu_hw_ctl_top_func *p = NULL;
	uint32_t base = VEU_REG_CTL_TOP(&veu_reg_o3);

	if ((priv == NULL) || (core == NULL)) {
		WB_ERROR("invalid params\n");
		return -EINVAL;
	}

	p = &core->func;
	wb_outp32(priv, base + DPU_CTL_TOP_DPU_CTL_WB0_SEL, p->wb0_sel.val);
	wb_outp32(priv, base + DPU_CTL_TOP_DPU_CTL_CFG_RDY_BOTH, p->cfg_rdy_both.val);

	return 0;
}

int veu_hw_scene_ctl_func_set(struct veu_data *priv,
		struct dpu_hw_scene_ctl_config *core)
{
	struct dpu_hw_scene_ctl_func *p = NULL;
	uint32_t base = VEU_REG_SCENE_CTL(&veu_reg_o3);

	if ((priv == NULL) || (core == NULL)) {
		WB_ERROR("invalid params\n");
		return -EINVAL;
	}

	p = &core->func;
	wb_outp32(priv, base + DPU_SCENE_CTL_DPU_CTL_MODULE_EN, p->module_en.val);
	wb_outp32(priv, base + DPU_SCENE_CTL_DPU_CTL_UPDT_EN, p->updt_en.val);
	wb_outp32(priv, base + DPU_SCENE_CTL_DPU_CTL_WB_DSCW_EN, p->wb_dscw_en.val);

	return 0;
}

void veu_hw_init(struct veu_data *priv)
{
	struct dpu_hw_blk_reg_map *hw_blk = NULL;
	veu_sys_top_ip_clk_en_t ip_clk_en_reg;
	veu_sys_top_dma_clk_en_t dma_clk_en_reg;
	veu_sys_top_clk_gt_bypass_t clk_gt_bypass_reg;
	uint32_t value;

	if (!g_wb_lp_en)
		return;

	WB_DEBUG("g_wb_lp_en enabled\n");

	hw_blk = &g_media1_crg_hw;
	hw_blk->paddr = MEDIA1_CRG_ADDR;
	hw_blk->size = MEDIA1_CRG_SIZE;
	REG_MAP(hw_blk->vaddr, hw_blk->paddr, hw_blk->size);

	value = DPU_REG_READ_BARE(hw_blk, M1_DPU_BYPASS_0);
	value &= ~(1U << 0);
	DPU_REG_WRITE_BARE(hw_blk, M1_DPU_BYPASS_0, value);

	/* enable veu all poweron module cfg hw clk auto cg */
	wb_outp32(priv, VEU_TOP + VEU_SYS_TOP_LBUS_AUTO_EN, 0xF);
	wb_outp32(priv, VEU_TOP + VEU_SYS_TOP_PCLK_CFG_AUTO_EN, 0x7);

	ip_clk_en_reg.val = wb_inp32(priv, VEU_TOP + VEU_SYS_TOP_IP_CLK_EN);
	ip_clk_en_reg.reg.ip_clk_pctl_auto_en = 0x7F;
	ip_clk_en_reg.reg.ip_cmd_pclk_ctl_auto_en = 0x1;
	ip_clk_en_reg.reg.ip_cmd_aclk_cfg_auto_en = 0x1;
	wb_outp32(priv, VEU_TOP + VEU_SYS_TOP_IP_CLK_EN, ip_clk_en_reg.val);

	dma_clk_en_reg.val = wb_inp32(priv, VEU_TOP + VEU_SYS_TOP_DMA_CLK_EN);
	dma_clk_en_reg.reg.ip_wb_core_aclk_cfg_auto_en = 0x1;
	dma_clk_en_reg.reg.ip_wb_tpc_aclk_cfg_auto_en = 0x1;
	wb_outp32(priv, VEU_TOP + VEU_SYS_TOP_DMA_CLK_EN, dma_clk_en_reg.val);

	wb_outp32(priv, VEU_TOP + VEU_SYS_TOP_PIPE_PCLK_EN, 0xF);

	/* enable poweron veu cfg clk hw auto en */
	value = DPU_REG_READ_BARE(hw_blk, M1_DPU_BYPASS_1);
	value |= (1U << 10);
	value &= ~(1U << 11);
	DPU_REG_WRITE_BARE(hw_blk, M1_DPU_BYPASS_1, value);

	/* enable poweron veu cfg clk */
	value = DPU_REG_READ_BARE(hw_blk, CLK_GT3_SET);
	value |= (3U << 0);
	DPU_REG_WRITE_BARE(hw_blk, CLK_GT3_SET, value);

	/* enable veu all poweron module core hw clk auto gating */
	wb_outp32(priv, VEU_TOP + VEU_SYS_TOP_MCLK_CDC_AUTO_EN, 0xF);
	wb_outp32(priv, VEU_TOP + VEU_SYS_TOP_MCLK_AUTO_EN, 0xF);
	wb_outp32(priv, VEU_TOP + VEU_SYS_TOP_ACLK_CDC_AUTO_EN, 0xF);
	wb_outp32(priv, VEU_TOP + VEU_SYS_TOP_ACLK_AUTO_EN, 0x3FF);

	ip_clk_en_reg.val = wb_inp32(priv, VEU_TOP + VEU_SYS_TOP_IP_CLK_EN);
	ip_clk_en_reg.reg.ip_clk_mctl_auto_en = 0x1;
	ip_clk_en_reg.reg.ip_cmd_aclk_ctl_auto_en = 0x1;
	ip_clk_en_reg.reg.ip_cmd_aclk_ch_auto_en = 0x1;
	wb_outp32(priv, VEU_TOP + VEU_SYS_TOP_IP_CLK_EN, ip_clk_en_reg.val);

	dma_clk_en_reg.val = wb_inp32(priv, VEU_TOP + VEU_SYS_TOP_DMA_CLK_EN);
	dma_clk_en_reg.reg.ip_rdma_aclk_auto_en = 0xFFFF;
	dma_clk_en_reg.reg.ip_rdma_aclk_dbg_cg_en = 0x1; /* default is clk enabled, disable on depend */
	dma_clk_en_reg.reg.ip_rdma_cdc_sync_mclk_auto_en = 0x1;
	dma_clk_en_reg.reg.ip_rdma_cdc_sync_aclk_auto_en = 0x1;
	dma_clk_en_reg.reg.ip_wb_mclk_auto_en = 0x1;
	dma_clk_en_reg.reg.ip_wb_aclk_auto_en = 0x1;
	dma_clk_en_reg.reg.ip_wb_cdcsync_aclk_auto_en = 0x1;
	dma_clk_en_reg.reg.ip_wb_cdcsync_mclk_auto_en = 0x1;
	wb_outp32(priv, VEU_TOP + VEU_SYS_TOP_DMA_CLK_EN, dma_clk_en_reg.val);

	wb_outp32(priv, VEU_TOP + VEU_SYS_TOP_PIPE_PCLK_EN, 0xFFF);

	clk_gt_bypass_reg.val = wb_inp32(priv, VEU_TOP + VEU_SYS_TOP_CLK_GT_BYPASS);
	clk_gt_bypass_reg.reg.dpu_veu_cdcsync_mclk_gt_bypass = 0x0;
	clk_gt_bypass_reg.reg.dpu_veu_cdcsync_aclk_gt_bypass = 0x0;
	wb_outp32(priv, VEU_TOP + VEU_SYS_TOP_CLK_GT_BYPASS, clk_gt_bypass_reg.val);

	REG_UNMAP(hw_blk->vaddr);
}
