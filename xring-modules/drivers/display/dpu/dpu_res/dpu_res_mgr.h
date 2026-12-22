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

#ifndef _DPU_RES_MGR_H_
#define _DPU_RES_MGR_H_

#include <linux/list.h>
#include <linux/kref.h>
#include <linux/mutex.h>
#include "dpu_cap.h"
#include "dpu_hw_parser.h"
#include "dpu_hw_intr.h"
#include "dpu_hw_top.h"
#include "dpu_hw_ctl_top.h"
#include "dpu_hw_scene_ctl.h"
#include "dpu_hw_dfx.h"
#include "dpu_hw_rch_top.h"
#include "dpu_hw_rch.h"
#include "dpu_hw_prepipe_top.h"
#include "dpu_hw_pre_scaler.h"
#include "dpu_hw_tm.h"
#include "dpu_hw_pre_hist.h"
#include "dpu_hw_pre_3dlut.h"
#include "dpu_hw_pre_scaler_1d.h"
#include "dpu_hw_pre_ltm.h"
#include "dpu_hw_pre_cmlite.h"
#include "dpu_hw_pre_de.h"
#include "dpu_hw_pre_hwblur.h"
#include "dpu_hw_mixer.h"
#include "dpu_hw_post_gamma.h"
#include "dpu_hw_post_3dlut.h"
#include "dpu_hw_postpq_top.h"
#include "dpu_hw_postpre_proc.h"
#include "dpu_hw_post_acad.h"
#include "dpu_hw_post_hist.h"
#include "dpu_hw_post_scaler.h"
#include "dpu_hw_post_pipe_top.h"
#include "dpu_hw_post_color_matrix.h"
#include "dpu_hw_post_gce.h"
#include "dpu_hw_post_lm.h"
#include "dpu_hw_post_cm.h"
#include "dpu_hw_post_lpus.h"
#include "dpu_hw_post_de.h"
#include "dpu_hw_post_spr.h"
#include "dpu_hw_post_demura.h"
#include "dpu_hw_post_demura_dcmp.h"
#include "dpu_hw_post_deburnin.h"
#include "dpu_hw_post_deburnin_dcmp.h"
#include "dpu_hw_dsc.h"
#include "dpu_hw_dsc_wdma.h"
#include "dpu_hw_dsc_rdma.h"
#include "dpu_hw_dsc_rdma_top.h"
#include "dpu_hw_wb_top.h"
#include "dpu_hw_wb.h"
#include "dpu_hw_wb_scaler.h"
#include "dpu_hw_glb.h"
#include "dpu_hw_outctrl_pre_cmps.h"
#include "dpu_hw_outctrl_pre_cmps_special.h"
#include "dpu_hw_lpctrl.h"
#include "dpu_addr_map.h"

struct dpu_res_mgr_ctx;
struct dpu_crtc;
struct dpu_virt_ctrl;

/**
 * dpu_res_blk - the resource block info for one hardware block,
 *                 it is the basic unit of resource manager
 * @list: the list head of this block
 * @refcount: the reference count of this block
 * @blk_type: the type of this block
 * @hw: the hardware block pointer
 * @deinit: the deinit func of this block
 */
struct dpu_res_blk {
	struct list_head list;

	atomic_t refcount;
	enum dpu_blk_type blk_type;
	struct dpu_hw_blk *hw;
	void (*deinit)(struct dpu_hw_blk *hw);
};

/**
 * dpu_res_chain - the all resources of one pipeline
 * @chain_list: the list head for managing the resources which on this chain
 * @pipe_id: the pipe id of this resource chain
 */
struct dpu_res_chain {
	struct list_head chain_list;

	int pipe_id;
};

/**
 * dpu_post_color_blks - the structure of dpu crtc color blocks
 */
struct dpu_post_color_blks {
	int postpipe_id;
	int gce_id;
	int lm_id;
	int cm_id;
	int scale_id;
	int de_id;
	int lut3d_id;
	int colormatrix_id;
	int usergamma_id;
	int lpus_id;
	int spr_id;
	int hist_id;
	int demura_id;
	int demura_dcmp_id;
	int deburnin_id;
	int deburnin_dcmp_id;
	int acad_id;
	int postpqtop_id;
	int postpreproc_id;
};

struct dpu_plane_color_blks {
	int prepipe_id;
	int scaler_id;
	int lut3d_id;
	int hist_id;
	int cmlite_id;
	int ltm_id;
	int de_id;
	int scaler1d_id;
	int hwblur_id;
};

/**
 * dpu_res_mgr_platform_ops - platform ops used for res manage
 * @post_pipe_res_reserve: reserve res for virt pipe at modeset stage
 * @post_pipe_res_release: release res for virt pipe at modeset stage
 * @global_res_reserve: reserve res for virt ctrl at probe state
 * @global_res_release: release res for virt ctrl at remove state
 * @get_mixer_feature: get mixer feature
 * @get_postpq_blk_id: get post pq blk id
 * @get_prepq_blk_id: get pre pq blk id
 * @get_rch_axi_id: get rch axi id
 */
struct dpu_res_mgr_platform_ops {
	int (*post_pipe_res_reserve)(struct dpu_res_mgr_ctx *ctx,
			struct dpu_crtc *dpu_crtc, u32 index, int blk_id);
	void (*post_pipe_res_release)(struct dpu_res_mgr_ctx *ctx,
			struct dpu_crtc *dpu_crtc);
	int (*global_res_reserve)(struct dpu_res_mgr_ctx *ctx,
			struct dpu_virt_ctrl *virt_ctrl);
	void (*global_res_release)(struct dpu_res_mgr_ctx *ctx,
			struct dpu_virt_ctrl *virt_ctrl);
	int (*get_mixer_feature)(struct drm_crtc *crtc,
			unsigned long crtc_type,
			unsigned long *feature);
	void (*get_postpq_blk_id)(u32 mixer_id,
			struct dpu_post_color_blks *blks);
	void (*get_prepq_blk_id)(u32 rch_id,
		struct dpu_plane_color_blks *blks);
	u32 (*get_rch_axi_id)(u32 rch_id, u32 axi_id);
};

/**
 * dpu_res_mgr_ctx - the resource manager context
 * @free_pool: the list head of free resources pool
 * @res_lock: context resource lock
 * @res_chain: the per pipeline resources
 * @rch_blk: rch hw blk for dma dbg irq
 * @scene_ctrl_hw_blk: scene ctrl hw for specific case
 * @dpu_cap: the hardware resources and capabilities
 * @platform_ops: the platform res ops
 * @dpu_hw_caps_info: dpu hardware resource information
 */
struct dpu_res_mgr_ctx {
	struct list_head free_pool[BLK_MAX];

	struct mutex res_lock;
	struct dpu_res_chain res_chain[MAX_RES_PIPELINE_COUNT];

	struct dpu_hw_blk *rch_hw_blk[RCH_MAX];
	struct dpu_hw_blk *scene_ctrl_hw_blk[MAX_SCENE_CTL_COUNT];

	struct dpu_cap dpu_cap;

	struct dpu_res_mgr_platform_ops *platform_ops;

	struct dpu_hw_res_caps_info dpu_hw_caps_info;
};

static inline struct dpu_res_blk *to_dpu_res_blk(struct list_head *list)
{
	return container_of(list, struct dpu_res_blk, list);
}

/**
 * dpu_res_mgr_context_init - init resource manager context
 * @ctx: [output param], the context pointer for allocating
 *       & initializing the resource manager context
 * @drm_dev: the drm device pointer
 *
 * Return: 0 on success, error code on failure
 */
int dpu_res_mgr_context_init(struct dpu_res_mgr_ctx **ctx,
		struct drm_device *drm_dev);

/**
 * dpu_res_mgr_context_cleanup - cleanup the resource manager context
 * @ctx: the resource manager context pointer
 */
void dpu_res_mgr_context_cleanup(struct dpu_res_mgr_ctx *ctx);

/**
 * dpu_res_mgr_block_reserve_feature - reserve a resource block with feature
 * @ctx: the resource manager context pointer
 * @pipe_id: the pipeline id
 * @blk_type: the block type which need to be reserved
 * @blk_feature: the block feature for reserving the specific block
 * @test_only: test the block of the given type can be reserved or not
 *
 * Return: valid hw block pointer on success, error pointer on failure
 */
struct dpu_hw_blk *dpu_res_mgr_block_reserve_feature(
		struct dpu_res_mgr_ctx *ctx, int pipe_id,
		enum dpu_blk_type blk_type, unsigned long blk_feature,
		bool test_only);

/**
 * dpu_res_mgr_block_reserve_id - reserve a resource block with id
 * @ctx: the resource manager context pointer
 * @pipe_id: the pipeline id
 * @blk_type: the block type which need to be reserved
 * @blk_id: the block id for reserving the specific block
 * @test_only: test the block of the given type can be reserved or not
 *
 * Return: valid hw block pointer on success, error pointer on failure
 */
struct dpu_hw_blk *dpu_res_mgr_block_reserve_id(
		struct dpu_res_mgr_ctx *ctx, int pipe_id,
		enum dpu_blk_type blk_type, u32 blk_id,
		bool test_only);

/**
 * dpu_res_mgr_block_reserve - reserve a resource block from free block pool
 * @ctx: the resource manager context pointer
 * @pipe_id: the pipeline id
 * @blk_type: the block type which need to be reserved
 * @test_only: test the block of the given type can be reserved or not
 *
 * Return: valid hw block pointer on success, error pointer on failure
 */
struct dpu_hw_blk *dpu_res_mgr_block_reserve(
		struct dpu_res_mgr_ctx *ctx, int pipe_id,
		enum dpu_blk_type blk_type, bool test_only);

/**
 * dpu_res_mgr_block_release - release a resource block to free block pool
 *
 * @ctx: the resource manager context pointer
 * @hw_blk: the hw block pointer which need to be released
 */
void dpu_res_mgr_block_release(struct dpu_res_mgr_ctx *ctx,
		struct dpu_hw_blk *hw_blk);

/**
 * dpu_res_mgr_register_platform_ops - register res mgr platform ops
 * @ctx: the resource manager context pointer
 */
void dpu_res_mgr_register_platform_ops(struct dpu_res_mgr_ctx *ctx);

#endif /* _DPU_RES_MGR_H_ */
