// SPDX-License-Identifier: GPL-2.0-only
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

#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/io.h>
#include "dpu_log.h"
#include "dpu_res_mgr.h"

struct dpu_blk_type_str {
	enum dpu_blk_type type;
	char *type_str;
};

/* block type string for converting enum to string */
static struct dpu_blk_type_str blk_type_str[] = {
	{BLK_NONE, "blk_no_defined"},
	{BLK_DPU_TOP, "blk_dpu_top"},
	{BLK_CTL_TOP, "blk_ctl_top"},
	{BLK_SCENE_CTL, "blk_scene_ctl"},
	{BLK_DFX, "blk_dfx_ctl"},
	{BLK_RCH_TOP, "blk_rch_top"},
	{BLK_RCH, "blk_rch"},
	{BLK_PREPIPE_TOP, "blk_prepipe_top"},
	{BLK_PRE_SCALER, "blk_pre_scaler"},
	{BLK_TM, "blk_pre_tm"},
	{BLK_PRE_3DLUT, "blk_pre_3dlut"},
	{BLK_PRE_HIST, "blk_pre_hist"},
	{BLK_PRE_SCALER_1D, "blk_pre_scaler_1d"},
	{BLK_PRE_LTM, "blk_pre_ltm"},
	{BLK_PRE_CMLITE, "blk_pre_cmlite"},
	{BLK_PRE_DE, "blk_pre_de"},
	{BLK_PRE_HWBLUR, "blk_pre_hwblur"},
	{BLK_MIXER, "blk_mixer"},
	{BLK_POST_PIPE_TOP, "blk_post_pipe_top"},
	{BLK_POST_PQ_TOP, "blk_post_pq_top"},
	{BLK_POST_PRE_PROC, "blk_post_pre_proc"},
	{BLK_ACAD, "blk_acad"},
	{BLK_POST_3DLUT, "blk_post_3dlut"},
	{BLK_POST_GAMMA, "blk_post_gamma"},
	{BLK_POST_HIST, "blk_post_hist"},
	{BLK_POST_SCALER, "blk_post_scaler"},
	{BLK_POST_GCE, "blk_post_gce"},
	{BLK_POST_LM, "blk_post_lm"},
	{BLK_POST_CM, "blk_post_cm"},
	{BLK_POST_LPUS, "blk_post_lpus"},
	{BLK_POST_COLOR_MATRIX, "blk_post_color_matrix"},
	{BLK_POST_DE, "blk_post_de"},
	{BLK_POST_SPR, "blk_post_spr"},
	{BLK_POST_DEMURA, "blk_post_demura"},
	{BLK_POST_DEMURA_DCMP, "blk_post_demura_dcmp"},
	{BLK_POST_DEBURIN, "blk_post_deburnin"},
	{BLK_POST_DEBURIN_DCMP, "blk_post_deburnin_dcmp"},
	{BLK_DSC, "blk_dsc"},
	{BLK_DSC_WDMA, "blk_dsc_wdma"},
	{BLK_DSC_RDMA, "blk_dsc_rdma"},
	{BLK_DSC_RDMA_TOP, "blk_dsc_rdma_top"},
	{BLK_WB_TOP, "blk_wb_top"},
	{BLK_WB, "blk_wb"},
	{BLK_OUTCTRL_PRE_CMPS, "blk_outctrl_pre_cmps"},
	{BLK_OUTCTRL_PRE_CMPS_SPECIAL, "blk_outctrl_pre_cmps_special"},
	{BLK_WB_SCALER, "blk_wb_scaler"},
	{BLK_DPU_INTR, "blk_dpu_intr"},
	{BLK_DPU_GLB, "blk_dpu_glb"},
	{BLK_LPCTRL, "blk_lpctrl"},
};

static void dpu_res_mgr_block_free(struct dpu_res_blk *res_blk)
{
	if (!res_blk)
		return;

	if (res_blk->deinit) {
		res_blk->deinit(res_blk->hw);
		res_blk->deinit = NULL;
	}
}

static void dpu_res_mgr_blocks_free(struct list_head *list_head)
{
	struct dpu_res_blk *res_blk = NULL;
	struct dpu_res_blk *temp = NULL;

	list_for_each_entry_safe(res_blk, temp, list_head, list) {
		list_del_init(&res_blk->list);
		dpu_res_mgr_block_free(res_blk);
		kfree(res_blk);
	}
}

static const char *_blk_type_to_str(enum dpu_blk_type type)
{
	int i;

	for (i = 0; i < ARRAY_SIZE(blk_type_str); i++)
		if (type == blk_type_str[i].type)
			return blk_type_str[i].type_str;

	return "invalid_blk_type";
}

static int dpu_res_mgr_block_alloc(
		struct dpu_res_mgr_ctx *ctx,
		struct dpu_cap *dpu_cap,
		u32 cap_idx,
		enum dpu_blk_type blk_type,
		uint8_t index)
{
	struct dpu_res_blk *res_blk;
	struct dpu_hw_blk *hw_blk_ptr;

	if (g_dpu_hw_caps_info[index].hw_blk_init) {
		hw_blk_ptr =  g_dpu_hw_caps_info[index].hw_blk_init(&dpu_cap->hw_base[blk_type][cap_idx],
				&dpu_cap->dpu_mem);
		if (IS_ERR_OR_NULL(hw_blk_ptr)) {
			DPU_ERROR("failed to do %s blk init\n", _blk_type_to_str(blk_type));
			return PTR_ERR(hw_blk_ptr);
		}
	} else {
		DPU_ERROR("why hw blk %s init func is NULL\n", _blk_type_to_str(blk_type));
		return -EINVAL;
	}

	res_blk = kzalloc(sizeof(*res_blk), GFP_KERNEL);
	if (!res_blk) {
		if (g_dpu_hw_caps_info[index].hw_blk_deinit)
			g_dpu_hw_caps_info[index].hw_blk_deinit(hw_blk_ptr);
		return -ENOMEM;
	}

	hw_blk_ptr->priv = (void *)res_blk;
	res_blk->blk_type = blk_type;
	res_blk->hw = hw_blk_ptr;
	res_blk->deinit = g_dpu_hw_caps_info[index].hw_blk_deinit;
	atomic_set(&res_blk->refcount, 0);
	if (blk_type == BLK_RCH)
		ctx->rch_hw_blk[cap_idx] = hw_blk_ptr;
	if (blk_type == BLK_SCENE_CTL)
		ctx->scene_ctrl_hw_blk[cap_idx] = hw_blk_ptr;

	mutex_lock(&ctx->res_lock);
	list_add_tail(&res_blk->list, &ctx->free_pool[blk_type]);
	mutex_unlock(&ctx->res_lock);

	return 0;
}

static int dpu_res_mgr_blocks_alloc(struct dpu_res_mgr_ctx *ctx,
		struct dpu_cap *dpu_cap)
{
	struct dpu_res_blk *blk_node = NULL;
	enum dpu_blk_type type;
	int ret = -EINVAL;
	int i, blk_id;

	for (i = 0; i < g_dpu_hw_caps_info_size; i++) {
		type = g_dpu_hw_caps_info[i].type;

		uint8_t index = i;

		for (blk_id = 0; blk_id < dpu_cap->blk_num[type]; blk_id++) {
			ret = dpu_res_mgr_block_alloc(ctx, dpu_cap, blk_id, type, index);
			if (ret) {
				DPU_ERROR("failed to alloc hw blk\n");
				goto err;
			}
		}
	}

	for (i = 0; i < BLK_MAX; i++) {
		list_for_each_entry(blk_node, &ctx->free_pool[i], list) {
			DPU_DEBUG("name: %s, id: %u\n",
				_blk_type_to_str(blk_node->blk_type),
				blk_node->hw->blk_id);
		}
	}

	return 0;
err:
	for (i = 0; i < BLK_MAX; i++)
		dpu_res_mgr_blocks_free(&ctx->free_pool[i]);
	return ret;
}

static int dpu_res_mgr_blocks_init(
		struct dpu_res_mgr_ctx *ctx,
		struct drm_device *drm_dev,
		struct dpu_cap *dpu_cap)
{
	int ret;

	ret = dpu_cap_init(drm_dev, dpu_cap);
	if (ret) {
		DPU_ERROR("failed to init dpu_cap, ret %d\n", ret);
		goto err;
	}

	ret = dpu_res_mgr_blocks_alloc(ctx, dpu_cap);
	if (ret) {
		DPU_ERROR("failed to alloc blocks, ret %d\n", ret);
		goto err;
	}

	return 0;
err:
	for (int i = 0; i < BLK_MAX; i++)
		dpu_res_mgr_blocks_free(&ctx->free_pool[i]);

	dpu_cap_deinit(dpu_cap);
	devm_iounmap(drm_dev->dev, dpu_cap->dpu_mem.base);
	return ret;
}

static int dpu_res_mgr_find_avail_chain(
		struct dpu_res_mgr_ctx *ctx,
		int pipe_id)
{
	int chain_id = -EINVAL;
	bool is_empty = false;
	int i;

	mutex_lock(&ctx->res_lock);
	for (i = 0; i < MAX_RES_PIPELINE_COUNT; i++) {
		/* reset the pipe of all empty chain */
		is_empty = list_empty(&ctx->res_chain[i].chain_list);
		if (is_empty)
			ctx->res_chain[i].pipe_id = -1;

		if (ctx->res_chain[i].pipe_id == pipe_id) {
			chain_id = i;
			break;
		}

		/* find a available slot */
		if (is_empty && (chain_id < 0))
			chain_id = i;
	}
	mutex_unlock(&ctx->res_lock);

	return chain_id;
}

static bool dpu_res_mgr_blk_id_compare(struct dpu_res_blk *blk_node,
		u32 blk_attr)
{
	int blk_id = blk_attr;
	int node_id = blk_node->hw->blk_id;

	if (blk_id < BLK_MAX && (node_id != blk_id))
		return false;

	return true;
}

static bool dpu_res_mgr_blk_feature_compare(struct dpu_res_blk *blk_node,
		u32 blk_attr)
{
	const unsigned long node_feature = blk_node->hw->features;
	int blk_feature = blk_attr;

	if (test_bit(blk_feature, &node_feature))
		return true;

	return false;
}

static struct dpu_res_blk *dpu_res_mgr_find_free_blk(
		struct dpu_res_mgr_ctx *ctx,
		struct dpu_res_chain *res_chain,
		enum dpu_blk_type blk_type,
		bool (*blk_compare)(struct dpu_res_blk *blk_node, u32 blk_attr),
		u32 blk_attr,
		bool test_only)
{
	struct dpu_res_blk *blk_node = NULL, *temp = NULL;
	bool found = false;

	mutex_lock(&ctx->res_lock);
	list_for_each_entry_safe(blk_node, temp, &ctx->free_pool[blk_type], list) {
		if (!blk_compare(blk_node, blk_attr))
			continue;

		if (!test_only) {
			list_move(&blk_node->list, &res_chain->chain_list);
			atomic_inc(&blk_node->refcount);
		}

		found = true;
		break;
	}
	mutex_unlock(&ctx->res_lock);

	if (!found) {
		DPU_ERROR("failed to reserve block %s\n",
				_blk_type_to_str(blk_type));
		return ERR_PTR(-ENOENT);
	}

	return blk_node;
}

static inline bool is_reused_blk(enum dpu_blk_type blk_type)
{
	switch (blk_type) {
	case BLK_RCH:
	case BLK_RCH_TOP:
	case BLK_PREPIPE_TOP:
	case BLK_TM:
	case BLK_PRE_SCALER:
	case BLK_PRE_3DLUT:
	case BLK_PRE_HIST:
	case BLK_PRE_SCALER_1D:
	case BLK_PRE_LTM:
	case BLK_PRE_CMLITE:
	case BLK_PRE_DE:
	case BLK_PRE_HWBLUR:
		return true;
	default:
		return false;
	}
}

static struct dpu_res_blk *dpu_res_mgr_find_reserved_blk(
		struct dpu_res_mgr_ctx *ctx,
		struct dpu_res_chain *res_chain,
		enum dpu_blk_type blk_type, int blk_id,
		bool test_only)
{
	struct dpu_res_blk *blk_node = NULL;
	bool found = false;

	if (!is_reused_blk(blk_type))
		return ERR_PTR(-EINVAL);

	if (blk_id >= BLK_MAX)
		return ERR_PTR(-EINVAL);

	mutex_lock(&ctx->res_lock);
	list_for_each_entry(blk_node, &res_chain->chain_list, list) {
		if ((blk_node->blk_type == blk_type)
				&& (blk_node->hw->blk_id == blk_id)) {
			found = true;
			break;
		}
	}
	mutex_unlock(&ctx->res_lock);

	if (!found)
		return NULL;

	if (!test_only)
		atomic_inc(&blk_node->refcount);

	return blk_node;
}

struct dpu_hw_blk *dpu_res_mgr_block_reserve_feature(
		struct dpu_res_mgr_ctx *ctx, int pipe_id,
		enum dpu_blk_type blk_type, unsigned long blk_feature,
		bool test_only)
{
	struct dpu_res_chain *chain_ptr;
	struct dpu_res_blk *res_blk;
	int chain_id;

	chain_id = dpu_res_mgr_find_avail_chain(ctx, pipe_id);
	if (chain_id < 0) {
		DPU_ERROR("pipe[%d] failed to get a chain slot %s-%lx\n",
				pipe_id, _blk_type_to_str(blk_type), blk_feature);
		return ERR_PTR(chain_id);
	}

	chain_ptr = &ctx->res_chain[chain_id];

	res_blk = dpu_res_mgr_find_free_blk(ctx, chain_ptr, blk_type,
			&dpu_res_mgr_blk_feature_compare,
			blk_feature, test_only);
	if (IS_ERR_OR_NULL(res_blk)) {
		DPU_ERROR("pipe[%d] failed to reserve block %s with feature %lx\n",
				pipe_id, _blk_type_to_str(blk_type), blk_feature);
		return ERR_PTR(-EBUSY);
	}

	chain_ptr->pipe_id = pipe_id;

	return res_blk->hw;
}

struct dpu_hw_blk *dpu_res_mgr_block_reserve_id(
		struct dpu_res_mgr_ctx *ctx, int pipe_id,
		enum dpu_blk_type blk_type, u32 blk_id,
		bool test_only)
{
	struct dpu_res_chain *chain_ptr;
	struct dpu_res_blk *res_blk;
	int chain_id;

	if (!ctx) {
		DPU_ERROR("ctx is null\n");
		return NULL;
	}

	chain_id = dpu_res_mgr_find_avail_chain(ctx, pipe_id);
	if (chain_id < 0) {
		DPU_ERROR("pipe[%d] failed to get a chain for slot %s-%u\n",
				pipe_id, _blk_type_to_str(blk_type), blk_id);
		return ERR_PTR(chain_id);
	}

	chain_ptr = &ctx->res_chain[chain_id];

	res_blk = dpu_res_mgr_find_reserved_blk(ctx,
			chain_ptr, blk_type, blk_id, test_only);
	if (!IS_ERR_OR_NULL(res_blk))
		return res_blk->hw;

	res_blk = dpu_res_mgr_find_free_blk(ctx, chain_ptr, blk_type,
			&dpu_res_mgr_blk_id_compare,
			blk_id, test_only);
	if (IS_ERR_OR_NULL(res_blk)) {
		DPU_ERROR("pipe[%d] failed to reserve block %s-%u\n",
				pipe_id, _blk_type_to_str(blk_type), blk_id);
		return ERR_PTR(-EBUSY);
	}

	chain_ptr->pipe_id = pipe_id;

	return res_blk->hw;
}

struct dpu_hw_blk *dpu_res_mgr_block_reserve(
		struct dpu_res_mgr_ctx *ctx, int pipe_id,
		enum dpu_blk_type blk_type, bool test_only)
{
	return dpu_res_mgr_block_reserve_id(ctx,
			pipe_id, blk_type, BLK_MAX, test_only);
}

void dpu_res_mgr_block_release(
		struct dpu_res_mgr_ctx *ctx,
		struct dpu_hw_blk *hw_blk)
{
	struct dpu_res_blk *res_blk;

	if (!ctx || !hw_blk) {
		DPU_ERROR("invalid parameters, %pK, %pK\n", ctx, hw_blk);
		return;
	}

	res_blk = (struct dpu_res_blk *)hw_blk->priv;

	if (atomic_sub_and_test(1, &res_blk->refcount)) {
		mutex_lock(&ctx->res_lock);
		list_move(&res_blk->list, &ctx->free_pool[res_blk->blk_type]);
		mutex_unlock(&ctx->res_lock);

		RES_DEBUG("release %s, id %u\n",
				_blk_type_to_str(res_blk->blk_type),
				res_blk->hw->blk_id);
	}
}

int dpu_res_mgr_context_init(struct dpu_res_mgr_ctx **ctx,
		struct drm_device *drm_dev)
{
	struct dpu_res_mgr_ctx *mgr_ctx;
	int i;
	int ret;

	if (*ctx || !drm_dev) {
		DPU_ERROR("invalid parameters, %pK, %pK\n", ctx, drm_dev);
		return -EINVAL;
	}

	mgr_ctx = kzalloc(sizeof(*mgr_ctx), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(mgr_ctx))
		return -ENOMEM;

	for (i = 0; i < BLK_MAX; i++)
		INIT_LIST_HEAD(&mgr_ctx->free_pool[i]);

	mutex_init(&mgr_ctx->res_lock);

	for (i = 0; i < MAX_RES_PIPELINE_COUNT; i++) {
		INIT_LIST_HEAD(&mgr_ctx->res_chain[i].chain_list);
		mgr_ctx->res_chain[i].pipe_id = -1;
	}

	ret = dpu_res_mgr_blocks_init(mgr_ctx, drm_dev, &mgr_ctx->dpu_cap);
	if (ret)
		goto failed;

	dpu_res_mgr_register_platform_ops(mgr_ctx);

	dpu_hw_addr_map_init();

	*ctx = mgr_ctx;

	return 0;
failed:
	DPU_ERROR("failed to init resource manager context, ret %d\n", ret);
	/*
	 * mgr_ctx has partially initialized members (dpu_cap/devm_iomap,
	 * blocks in free_pool/chain_list). Reuse common cleanup to avoid leaks.
	 */
	dpu_res_mgr_context_cleanup(mgr_ctx);
	return ret;
}

void dpu_res_mgr_context_cleanup(struct dpu_res_mgr_ctx *ctx)
{
	int i;

	if (!ctx) {
		DPU_ERROR("invalid parameters\n");
		return;
	}

	dpu_hw_addr_map_deinit();

	for (i = 0; i < MAX_RES_PIPELINE_COUNT; i++)
		dpu_res_mgr_blocks_free(&ctx->res_chain[i].chain_list);

	dpu_cap_deinit(&ctx->dpu_cap);

	for (i = 0; i < BLK_MAX; i++)
		dpu_res_mgr_blocks_free(&ctx->free_pool[i]);

	mutex_destroy(&ctx->res_lock);

	kfree(ctx);
}
