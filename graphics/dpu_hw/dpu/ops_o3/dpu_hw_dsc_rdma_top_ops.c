/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (c) 2025-2025 XRing Technologies Co., Ltd.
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

#include "dpu_hw_dsc_rdma_top_ops.h"
#include "dpu_dsc_rd_top.h"

void dsc_rdma_top_depack_cfg(struct dpu_hw_blk *hw, struct dsc_rd_depack_cfg *cfg)
{
	dpu_dsc_rd_top_depack_cfg_t depack_cfg;

	if (!hw) {
		DPU_ERROR("Invalid parameter\n");
		return;
	}

	depack_cfg.val = DPU_REG_READ(hw, DPU_DSC_RD_TOP_DEPACK_CFG);

	switch (cfg->rd_pos) {
	case RD_POS_DSC:
		depack_cfg.reg.dsc_sel = 1;
		break;
	case RD_POS_DEBURNIN:
		depack_cfg.reg.dbr_sel = 1;
		break;
	case RD_POS_DRMURA:
		depack_cfg.reg.dmr_sel = 1;
		break;
	default:
		break;
	}

	if (cfg->rd_pos == RD_POS_DSC) {
		if (cfg->sbs_mode) {
			depack_cfg.reg.single_sbs_sel = 1;
			depack_cfg.reg.refresh_sel = 0x3;
		} else if (cfg->dsi_port == 0) {
			depack_cfg.reg.refresh_sel = 0x1;
		} else if (cfg->dsi_port == 1) {
			depack_cfg.reg.refresh_sel = 0x2;
		}
	}

	DPU_DEBUG("depack_cfg:%#x dsc:%d dbr:%d dmr:%d sbs:%d refresh_sel:%d\n",
			depack_cfg.val, depack_cfg.reg.dsc_sel, depack_cfg.reg.dbr_sel, depack_cfg.reg.dmr_sel,
			depack_cfg.reg.single_sbs_sel, depack_cfg.reg.refresh_sel);
	DPU_REG_WRITE(hw, DPU_DSC_RD_TOP_DEPACK_CFG, depack_cfg.val, DIRECT_WRITE);

	/* enable dsc rdma irq */
	DPU_REG_WRITE(hw, DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_MASK, 0x0, DIRECT_WRITE);
	DPU_REG_WRITE(hw, DPU_DSC_RD_TOP_DD_TOP_RD_INT_2_INT_MASK, 0x0, DIRECT_WRITE);
}

void dsc_rdma_top_disable(struct dpu_hw_blk *hw, enum dsc_rd_pos rd_pos)
{
	dpu_dsc_rd_top_depack_cfg_t depack_cfg;

	if (!hw) {
		DPU_ERROR("Invalid parameter\n");
		return;
	}

	depack_cfg.val = DPU_REG_READ(hw, DPU_DSC_RD_TOP_DEPACK_CFG);

	switch (rd_pos) {
	case RD_POS_DSC:
		depack_cfg.reg.dsc_sel = 0;
		break;
	case RD_POS_DEBURNIN:
		depack_cfg.reg.dbr_sel = 0;
		break;
	case RD_POS_DRMURA:
		depack_cfg.reg.dmr_sel = 0;
		break;
	default:
		break;
	}

	if (rd_pos == RD_POS_DSC) {
		depack_cfg.reg.single_sbs_sel = 0;
		depack_cfg.reg.refresh_sel = 0;
	}

	DPU_DEBUG("val:%#x dsc:%d dbr:%d dmr:%d sbs:%d refresh_sel:%d\n",
			depack_cfg.val, depack_cfg.reg.dsc_sel, depack_cfg.reg.dbr_sel, depack_cfg.reg.dmr_sel,
			depack_cfg.reg.single_sbs_sel, depack_cfg.reg.refresh_sel);
	DPU_REG_WRITE(hw, DPU_DSC_RD_TOP_DEPACK_CFG, depack_cfg.val, DIRECT_WRITE);
}

void dsc_rdma_top_status_dump(struct dpu_hw_blk *hw)
{
	dpu_dsc_rd_top_depack_cfg_t depack_cfg;

	depack_cfg.val = DPU_REG_READ(hw, DPU_DSC_RD_TOP_DEPACK_CFG);
	DPU_INFO("[dsc_rdma_top depack]:0x%x (dsc:%d dbr:%d dmr:%d sbs:%d refresh:%d obuf:%d)\n",
			depack_cfg.val,
			depack_cfg.reg.dsc_sel, depack_cfg.reg.dbr_sel,
			depack_cfg.reg.dmr_sel, depack_cfg.reg.single_sbs_sel,
			depack_cfg.reg.refresh_sel, depack_cfg.reg.obuf_id);
	DPU_INFO("[dsc_rdma_top irq1%d] 0x%x: 0x%x\n", hw->blk_id,
			DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_RAW,
			DPU_REG_READ(hw, DPU_DSC_RD_TOP_DD_TOP_RD_INT_INT_RAW));
}
