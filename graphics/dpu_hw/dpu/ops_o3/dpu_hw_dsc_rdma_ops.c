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
#include "dpu_hw_dsc_rdma_ops.h"
#include "dpu_hw_dsc_wdma_ops.h"
#include "dpu_dsc_rdma.h"

#define GET_DSC_RDMA_BASE(offset) (0x100 + (offset))
#define GET_DSC_RDMA_TOP_BASE(offset) (0 + offset)

void dsc_rdma_layer_config(struct dpu_hw_blk *hw, struct dsc_rd_layer_cfg *layer_cfg)
{
	dpu_dsc_rdma_rd_data_size_cfg_t data_size_cfg = {0};
	uint32_t cfg_type = layer_cfg->use_cmdlist ? CMDLIST_WRITE : DIRECT_WRITE;
	DPU_DEBUG("config with %s\n", layer_cfg->use_cmdlist ? "cmdlist" : "direct");

	data_size_cfg.reg.rd_data_width = layer_cfg->width;
	data_size_cfg.reg.rd_data_height = layer_cfg->height;
	DPU_REG_WRITE(hw, DPU_DSC_RDMA_RD_DATA_SIZE_CFG,
			data_size_cfg.val, cfg_type);
	DPU_REG_WRITE(hw, DPU_DSC_RDMA_RD_DATA_STRIDE_CFG,
			layer_cfg->stride, cfg_type);

	DPU_REG_WRITE(hw, DPU_DSC_RDMA_RD_BASE_ADDR_0,
		GET_LOW32_ADDR(layer_cfg->rdma_base_addr), cfg_type);
	DPU_REG_WRITE(hw, DPU_DSC_RDMA_RD_BASE_ADDR_1,
		GET_HIGH32_ADDR(layer_cfg->rdma_base_addr), cfg_type);

	/* enable dsc rdma irq */
	DPU_REG_WRITE(hw, DPU_DSC_RDMA_RD_INT_INT_MASK, 0x0, cfg_type);
}

void dsc_rdma_axi_cfg(struct dpu_hw_blk *hw, struct dsc_rd_axi_cfg *axi_cfg)
{
}

void dsc_rdma_secure_mode(struct dpu_hw_blk *hw, uint8_t secure_en)
{
}

void dsc_rdma_status_dump(struct dpu_hw_blk *hw)
{
	dpu_dsc_rdma_rd_data_size_cfg_t size_cfg;
	u32 addr_low, addr_high;
	u64 base_addr;

	addr_low = DPU_REG_READ(hw, DPU_DSC_RDMA_RD_BASE_ADDR_0);
	addr_high = DPU_REG_READ(hw, DPU_DSC_RDMA_RD_BASE_ADDR_1);
	base_addr = ((u64)addr_high << 32) | addr_low;
	DPU_INFO("[dsc_rdma%d] addr:0x%llx\n", hw->blk_id, base_addr);

	size_cfg.val = DPU_REG_READ(hw, DPU_DSC_RDMA_RD_DATA_SIZE_CFG);
	DPU_INFO("[dsc_rdma%d] hsize:%u vsize:%u stride:%u\n", hw->blk_id,
			size_cfg.reg.rd_data_width, size_cfg.reg.rd_data_height,
			DPU_REG_READ(hw, DPU_DSC_RDMA_RD_DATA_STRIDE_CFG));

	DPU_INFO("[dsc rdma irq raw%d] 0x%x: 0x%x\n", hw->blk_id,
			DPU_DSC_RDMA_RD_INT_INT_RAW,
			DPU_REG_READ(hw, DPU_DSC_RDMA_RD_INT_INT_RAW));
	DPU_INFO("[dsc rdma dbg%d] 0x%x: 0x%x\n", hw->blk_id,
			DPU_DSC_RDMA_DEBUG,
			DPU_REG_READ(hw, DPU_DSC_RDMA_DEBUG));
	DPU_INFO("[dsc rdma dbg2%d] 0x%x: 0x%x\n", hw->blk_id,
			DPU_DSC_RDMA_DEBUG2,
			DPU_REG_READ(hw, DPU_DSC_RDMA_DEBUG2));
}
