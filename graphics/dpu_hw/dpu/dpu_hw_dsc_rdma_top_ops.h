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

#ifndef DPU_HW_DSC_RDMA_TOP_H
#define DPU_HW_DSC_RDMA_TOP_H

#include "dpu_hw_common.h"

enum dsc_rd_pos {
	RD_POS_DSC,
	RD_POS_DEBURNIN,
	RD_POS_DRMURA
};

struct dsc_rd_depack_cfg {
	enum dsc_rd_pos rd_pos;
	bool sbs_mode;
	uint32_t dsi_port;
};

void dsc_rdma_top_depack_cfg(struct dpu_hw_blk *hw, struct dsc_rd_depack_cfg *depack_cfg);

void dsc_rdma_top_disable(struct dpu_hw_blk *hw, enum dsc_rd_pos rd_pos);

void dsc_rdma_top_status_dump(struct dpu_hw_blk *hw);

#endif
