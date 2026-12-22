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

#ifndef _DPU_FlOW_CTRL_COMMON_H_
#define _DPU_FlOW_CTRL_COMMON_H_

#include "dpu_flow_ctrl.h"

void dpu_flow_static_module_init(struct dpu_flow_ctrl *flow_ctrl, DPU_IOMEM dpu_base);
void dpu_flow_line_buf_init(struct dpu_flow_ctrl *flow_ctrl);

void dpu_flow_obuf_level_get(void *data, struct obuf_parms *obuf_cfg);

void dpu_flow_qos_cmdlist_get(void *in_data, void *out_data);
void dpu_flow_qos_mmu_get(void *in_data, void *out_data);
void dpu_flow_qos_dsc_rdma_get(void *in_data, void *out_data);
void dpu_flow_qos_dsc_wdma_get(void *in_data, void *out_data);
void dpu_flow_qos_wb_wdma_get(void *in_data, void *out_data);
void dpu_flow_qos_rch_rdma_get(void *in_data, void *out_data);

#endif /* _DPU_FlOW_CTRL_COMMON_H_ */
