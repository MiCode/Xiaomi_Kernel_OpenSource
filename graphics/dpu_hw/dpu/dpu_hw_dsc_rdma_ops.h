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

#ifndef _DPU_HW_DSC_RDMA_OPS_H_
#define _DPU_HW_DSC_RDMA_OPS_H_

#include "dpu_hw_common.h"
#include "dpu_hw_format.h"
#include "dpu_hw_dsc_rdma_top_ops.h"

struct dsc_rd_axi_cfg {
	uint8_t burst_split_en;
	uint8_t burst_split_unit;
	uint8_t burst_len;
	uint8_t qos;
};

struct dsc_rd_layer_cfg {
	uint64_t rdma_base_addr;
	uint32_t width;
	uint32_t height;
	uint32_t stride;
	enum pack_data_format format;
	enum dsc_rd_pos rd_pos;
	bool use_cmdlist;
	bool sbs_mode;
};

/**
 * dsc_rdma_layer_config - config layer info for dsc rdma
 *
 * @hw: hw res of dsc rdma
 * @layer_cfg: layer configure info
 */
void dsc_rdma_layer_config(struct dpu_hw_blk *hw, struct dsc_rd_layer_cfg *layer_cfg);

/**
 * dsc_rdma_axi_cfg - config axi info for dsc rdma
 *
 * @hw: hw res of dsc rdma
 * @axi_cfg: axi configure info
 */
void dsc_rdma_axi_cfg(struct dpu_hw_blk *hw, struct dsc_rd_axi_cfg *axi_cfg);

/**
 * dsc_rdma_secure_mode - config secure mode for dsc rdma
 *
 * @hw: hw res of dsc rdma
 * @secure_en: boolen state for secure mode
 */
void dsc_rdma_secure_mode(struct dpu_hw_blk *hw, uint8_t secure_en);

/**
 * dsc_rdma_status_dump - dump dsc rdma status
 *
 * @hw: hw res of dsc rdma
 */
void dsc_rdma_status_dump(struct dpu_hw_blk *hw);

#endif
