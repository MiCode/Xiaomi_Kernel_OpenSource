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

#include <stddef.h>

#include "osal.h"
#include "dpu_list.h"
#include "dpu_log.h"
#include "dpu_res_mgr.h"
#include "dpu_hw_outctrl.h"
#include "dpu_hw_init_module_ops.h"
#include "dpu_flow_ctrl.h"

struct dpu_res_mgr_ctx g_res_mgr;

void dpu_res_mgr_hw_blk_list_add(struct list_head *list)
{
	list_add(list, &g_res_mgr.hw_pool);
}

static void dpu_res_mgr_hw_blk_deinit(struct dpu_hw_blk *hw_blk,
		enum DPU_BLK_TYPE blk_type)
{
	struct list_head *pos = NULL;
	list_for_each(pos, &g_res_mgr.hw_pool) {
		struct dpu_hw_blk_info *blk_node = container_of(pos, struct dpu_hw_blk_info, list);
		if (blk_type == blk_node->blk_type) {
			DPU_INFO("hw blk deinit: blk_type: %a, blk_index: %d\n", blk_node->type_str, blk_node->blk_index);
			blk_node->deinit(hw_blk);
		}
	}
}
int32_t dpu_res_mgr_block_alloc(struct dpu_res_mgr_ctx *ctx, struct dpu_hw_blk_info *blk_node)
{
	struct dpu_hw_blk *hw_blk_ptr;
	struct dpu_res_blk *res_blk;
	uint16_t blk_index;

	blk_index = blk_node->blk_index;
	hw_blk_ptr = blk_node->init(&ctx->dpu_cap, blk_index);
	if (!hw_blk_ptr) {
		DPU_ERROR("failed to init block\n");
		return -1;
	}

	res_blk = dpu_mem_alloc(sizeof(*res_blk));
	if (!res_blk) {
		DPU_ERROR("failed to allocate memory for res_blk\n");
		dpu_res_mgr_hw_blk_deinit(hw_blk_ptr, blk_node->blk_type);
		return -1;
	}

	hw_blk_ptr->priv = (void *)res_blk;
	res_blk->blk_type = blk_node->blk_type;
	res_blk->hw = hw_blk_ptr;
	list_add(&res_blk->list, &ctx->free_pool);
	return 0;
}

static int32_t dpu_res_mgr_blocks_alloc(struct dpu_res_mgr_ctx *ctx,
		struct dpu_cap *dpu_cap)
{
	int32_t ret = 0;
	struct list_head *pos = NULL;
	list_for_each(pos, &g_res_mgr.hw_pool) {
		struct dpu_hw_blk_info *blk_node = container_of(pos, struct dpu_hw_blk_info, list);
		DPU_DEBUG("blk_name: %a, blk_index: %d, blk_type: %d\n",
			blk_node->type_str, blk_node->blk_index, blk_node->blk_type);
		dpu_res_mgr_block_alloc(ctx, blk_node);
	}

	return ret;
}

static void dpu_res_mgr_blocks_free(struct list_head *list_head)
{
	struct list_head *pos = NULL;

	list_for_each(pos, &g_res_mgr.free_pool) {
		struct dpu_res_blk *blk_node = container_of(pos, struct dpu_res_blk, list);
		list_del(&blk_node->list);
		dpu_res_mgr_hw_blk_deinit(blk_node->hw, blk_node->blk_type);
		dpu_mem_free(blk_node);
	}
}

struct dpu_hw_blk *get_hw_blk(enum DPU_BLK_TYPE blk_type, uint32_t blk_id)
{
	struct list_head *pos = NULL;

	list_for_each(pos, &g_res_mgr.free_pool) {
		struct dpu_res_blk *blk_node = container_of(pos, struct dpu_res_blk, list);

		if (blk_node->blk_type != blk_type)
			continue;
		if (blk_node->hw->blk_id == blk_id)
			return blk_node->hw;
	}
	DPU_WARN("not found blk_type %u, blk_id %u\n", blk_type, blk_id);
	return NULL;
}

struct dpu_iomem* get_dpu_mem(void)
{
	return &g_res_mgr.dpu_cap.dpu_mem;
}

int32_t dpu_res_mgr_init(void)
{
	int32_t ret;

	DPU_DEBUG("+\n");
	INIT_LIST_HEAD(&g_res_mgr.free_pool);
	INIT_LIST_HEAD(&g_res_mgr.hw_pool);
	ret = dpu_cap_init(&g_res_mgr);
	if (ret) {
		DPU_ERROR("failed to init dpu_cap, ret %d\n", ret);
		return ret;
	}

	ret = dpu_res_mgr_blocks_alloc(&g_res_mgr, &g_res_mgr.dpu_cap);
	if (ret) {
		DPU_ERROR("failed to alloc blocks, ret %d\n", ret);
		goto err;
	}

	/* init flow static module dpu base */
	dpu_flow_static_module_init(g_res_mgr.dpu_cap.dpu_mem.base);

	dpu_hw_addr_map_init();
	DPU_DEBUG("-\n");
	return 0;
err:
	dpu_res_mgr_blocks_free(&g_res_mgr.free_pool);
	return ret;
}
