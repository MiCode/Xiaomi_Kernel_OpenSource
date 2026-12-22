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

#include "dpu_hw_dsc_wdma_ops.h"
#include "dpu_dsc_wdma.h"
#include "dpu_wdma_top.h"

void dsc_wdma_layer_config(struct dpu_hw_blk *hw, struct dsc_wr_layer_cfg *layer_cfg)
{
	dpu_dsc_wdma_wr_data_size_cfg_t data_size_cfg = {0};
	uint32_t cfg_type = layer_cfg->use_cmdlist ? CMDLIST_WRITE : DIRECT_WRITE;
	DPU_DEBUG("config with %s\n", layer_cfg->use_cmdlist ? "cmdlist" : "direct");

	data_size_cfg.reg.dsc_wdma_hsize = layer_cfg->hsize;
	data_size_cfg.reg.dsc_wdma_vsize = layer_cfg->vsize;
	DPU_REG_WRITE(hw, DPU_DSC_WDMA_WR_DATA_SIZE_CFG, data_size_cfg.val, cfg_type);

	DPU_REG_WRITE(hw, DPU_DSC_WDMA_WR_DATA_STRIDE_CFG, layer_cfg->stride, cfg_type);

	DPU_REG_WRITE(hw, DPU_DSC_WDMA_WR_BASE_ADDR_0,
			GET_LOW32_ADDR(layer_cfg->wdma_base_addr), cfg_type);
	DPU_REG_WRITE(hw, DPU_DSC_WDMA_WR_BASE_ADDR_1,
			GET_HIGH32_ADDR(layer_cfg->wdma_base_addr), cfg_type);
}

void dsc_wdma_axi_cfg(struct dpu_hw_blk *hw, struct dsc_wr_axi_cfg *axi_cfg)
{
	dpu_dsc_wdma_axi_cfg_0_t axi_cfg_0 = {0};
	uint32_t cfg_type = axi_cfg->use_cmdlist ? CMDLIST_WRITE : DIRECT_WRITE;
	DPU_DEBUG("config with %s\n", axi_cfg->use_cmdlist ? "cmdlist" : "direct");

	axi_cfg_0.reg.dsc_wdma_outstanding_num = 31;
	axi_cfg_0.reg.dsc_wdma_burst_len = 15;
	axi_cfg_0.reg.dsc_wdma_boundary_en = 1;
	axi_cfg_0.reg.dd_ln_data_32byte_align_en = axi_cfg->dd_in_data_32byte_align_en;

	DPU_REG_WRITE(hw, DPU_DSC_WDMA_AXI_CFG_0, axi_cfg_0.val, cfg_type);
}

void dsc_wdma_mem_lp_ctl(struct dpu_hw_blk *hw, uint8_t auto_en)
{
}

void dsc_wdma_secure_mode(struct dpu_hw_blk *hw, uint8_t secure_en)
{
}

void dsc_wb_top_dbg_enable(struct dpu_hw_blk *hw, bool enable)
{
	if (enable)
		DPU_REG_WRITE(hw, DPU_WDMA_TOP_WDMA_DBG_INT_INT_MASK, 0x0, DIRECT_WRITE);
	else
		DPU_REG_WRITE(hw, DPU_WDMA_TOP_WDMA_DBG_INT_INT_MASK, 0xFFFFFFFF, DIRECT_WRITE);
}

void dsc_wb_top_dbg_dump(struct dpu_hw_blk *hw)
{
	DPU_INFO("dsc_wb_top_dbg_dump:%#x\n", DPU_REG_READ(hw, DPU_WDMA_TOP_WDMA_DBG_INT_INT_RAW));
}

void dsc_wdma_status_dump(struct dpu_hw_blk *hw)
{
	dpu_dsc_wdma_wr_data_size_cfg_t size_cfg;
	u32 addr_low, addr_high, stride;
	u64 base_addr;

	addr_low = DPU_REG_READ(hw, DPU_DSC_WDMA_WR_BASE_ADDR_0);
	addr_high = DPU_REG_READ(hw, DPU_DSC_WDMA_WR_BASE_ADDR_1);
	base_addr = ((u64)(addr_high & 0xFFF) << 32) | addr_low;
	DPU_INFO("[dsc_wdma%d] addr:0x%llx\n", hw->blk_id, base_addr);

	size_cfg.val = DPU_REG_READ(hw, DPU_DSC_WDMA_WR_DATA_SIZE_CFG);
	stride = DPU_REG_READ(hw, DPU_DSC_WDMA_WR_DATA_STRIDE_CFG);
	DPU_INFO("[dsc_wdma%d] hsize:%u vsize:%u stride:%u\n",
			hw->blk_id,
			size_cfg.reg.dsc_wdma_hsize,
			size_cfg.reg.dsc_wdma_vsize,
			stride);
}