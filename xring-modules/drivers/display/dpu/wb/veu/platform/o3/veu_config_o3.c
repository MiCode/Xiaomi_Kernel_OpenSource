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

#include "config/veu_config_common.h"
#include "config/veu_defs_common.h"

#include "veu_hw_config.h"
#include "dpu_cmdlist_node.h"
#include "veu_hw_base_addr_o3.h"


uint64_t veu_cmdlist_event_get(bool is_last_stripe)
{
	return is_last_stripe ?
			(VEU_WB_RELOAD | VEU_RDMA_RELOAD | VEU_PREPQ_RELOAD | VEU_WB_SLICE_DONE) :
			(VEU_WB_RELOAD | VEU_RDMA_RELOAD | VEU_PREPQ_RELOAD);
}

static int veu_platform_setup_config(struct veu_data *priv)
{
	return veu_smmu_init(priv);
}

const struct veu_platform_config veu_config_o3 = {
	.reg_offset = &veu_reg_o3,
	.ops = &veu_ops_o3,
	.setup_config = veu_platform_setup_config,
};

