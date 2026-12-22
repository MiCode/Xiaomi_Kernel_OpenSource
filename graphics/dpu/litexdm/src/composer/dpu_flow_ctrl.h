// SPDX-License-Identifier: GPL-2.0-only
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
#ifndef _LITE_DPU_flOW_CTRL_H_
#define _LITE_DPU_flOW_CTRL_H_

#include "dpu_hw_rch.h"
#include "dpu_hw_dsi.h"
#include "dpu_hw_obuf.h"
#include "dsi_hw_tmg_ops.h"

void dpu_flow_static_module_cfg(uint32_t part_id);
void dpu_flow_static_module_init(DPU_IOMEM dpu_base);

void dpu_flow_rdma_qos_get(struct rdma_qos_level *cfg, uint32_t scene_id);
void dpu_flow_rdma_lbuf_level_ops_init(struct dpu_hw_rch_ops *ops);

int dsi_flow_obuf_mem_layout_get(const char *path);
uint32_t dsi_flow_tmg_obufen_get(uint32_t blk_id, bool sbs_en);
void dsi_flow_tmg_obuf_level_get(struct dsi_tmg_cfg *tmg, struct obuf_parms *obuf);

#endif //_LITE_DPU_flOW_CTRL_H_