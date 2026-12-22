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
/* Copyright (c) 2015-2018, The Linux Foundation. All rights reserved. */

#ifndef _DPU_HW_DSC_RDMA_TOP_H_
#define _DPU_HW_DSC_RDMA_TOP_H_

#include "dpu_hw_parser.h"
#include "dpu_hw_common.h"
#include "dpu_hw_dsc_rdma_top_ops.h"
#include "dpu_hw_dmmu_tbu_ops.h"

/**
 * dpu_hw_dsc_rdma_top_ops - the virtual function table of dsc_rdma_top class
 */
struct dpu_hw_dsc_rdma_top_ops {
	void (*depack_cfg)(struct dpu_hw_blk *hw, struct dsc_rd_depack_cfg *depack_cfg);

	void (*disable)(struct dpu_hw_blk *hw, enum dsc_rd_pos rd_pos);

	void (*status_dump)(struct dpu_hw_blk *hw);
};

/**
 * dpu_hw_dsc_rdma_top - dsc_rdma_top hardware object
 * @hw: the dsc_rdma_top hardware info
 * @blk_cap: the dsc_rdma_top hardware resource and capability
 * @ops: the dsc_rdma_top function table
 */
struct dpu_hw_dsc_rdma_top {
	struct dpu_hw_blk hw;
	const struct dpu_hw_base *blk_cap;

	struct dpu_hw_dsc_rdma_top_ops ops;
};

static inline struct dpu_hw_dsc_rdma_top *to_dpu_hw_dsc_rdma_top(
		struct dpu_hw_blk *hw)
{
	return container_of(hw, struct dpu_hw_dsc_rdma_top, hw);
}

/**
 * dpu_hw_dsc_rdma_top_init - init one dsc_rdma_top hw block with its capability
 * @base: the dsc_rdma_top capability pointer to indicate the capability
 * @base_mem: dpu base memory info
 *
 * Return: valid hw block pointer on success, error pointer on failure
 */
struct dpu_hw_blk *dpu_hw_dsc_rdma_top_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem);

/**
 * dpu_hw_dsc_rdma_top_deinit - deinit one dsc_rdma_top hw block with base hw block pointer
 * @hw: base hw block pointer
 */
void dpu_hw_dsc_rdma_top_deinit(struct dpu_hw_blk *hw);

#endif
