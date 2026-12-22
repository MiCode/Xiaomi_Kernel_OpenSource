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

#ifndef DPU_RES_MGR_H
#define DPU_RES_MGR_H

#include "dpu_list.h"
#include "dpu_hw_res_parser.h"
#include "dpu_hw_common.h"

#include "dpu_hw_intr.h"
#include "dpu_hw_ctl_top.h"
#include "dpu_hw_scene_ctl.h"
#include "dpu_hw_rch_top.h"
#include "dpu_hw_rch.h"
#include "dpu_hw_mixer.h"
#include "dpu_hw_dsc.h"
#include "dpu_hw_wb_top.h"
#include "dpu_hw_wb.h"
#include "dpu_hw_wb_scaler.h"
#include "dpu_post_color.h"
#include "dpu_pre_color.h"
#include "dpu_addr_map.h"

enum DPU_BLK_TYPE {
	BLK_NONE = 0x0,
	BLK_DPU_TOP,
	BLK_CTL_TOP,
	BLK_SCENE_CTL,
	BLK_DFX,
	BLK_RCH_TOP,
	BLK_RCH,
	BLK_PREPIPE_TOP,
	BLK_TM,
	BLK_PRE_SCALER,
	BLK_PRE_HIST,
	BLK_PRE_3DLUT,
	BLK_PRE_SCALER_1D,
	BLK_PRE_LTM,
	BLK_PRE_CMLITE,
	BLK_PRE_DE,
	BLK_PRE_HWBLUR,
	BLK_MIXER,
	BLK_POST_PIPE_TOP,
	BLK_POST_PQ_TOP,
	BLK_POST_PRE_PROC,
	BLK_ACAD,
	BLK_POST_3DLUT,
	BLK_POST_GAMMA,
	BLK_POST_HIST,
	BLK_POST_SCALER,
	BLK_POST_GCE,
	BLK_POST_LM,
	BLK_POST_CM,
	BLK_POST_LPUS,
	BLK_POST_COLOR_MATRIX,
	BLK_POST_DE,
	BLK_POST_SPR,
	BLK_POST_DEMURA,
	BLK_POST_DEMURA_DCMP,
	BLK_POST_DEBURIN,
	BLK_POST_DEBURIN_DCMP,
	BLK_DSC,
	BLK_DSC_WDMA,
	BLK_DSC_RDMA,
	BLK_DSC_RDMA_TOP,
	BLK_WB_TOP,
	BLK_WB,
	BLK_WB_PIPE,
	BLK_PRE_CMPS,
	BLK_PRE_CMPS_SPECIAL,
	BLK_OUTCTRL_PRE_CMPS,
	BLK_OUTCTRL_PRE_CMPS_SPECIAL,
	BLK_WB_SCALER,
	BLK_DPU_INTR,
	BLK_DPU_GLB,
	BLK_LPCTRL,
	BLK_MAX
};

struct dpu_res_blk {
	struct list_head list;
	enum DPU_BLK_TYPE blk_type;
	struct dpu_hw_blk *hw;
};

struct dpu_hw_blk_info {
	struct list_head list;
	enum DPU_BLK_TYPE blk_type;
	uint16_t blk_index;
	char *type_str;
	void (*deinit)(struct dpu_hw_blk *hw);
	struct dpu_hw_blk *(*init)(struct dpu_cap *dpu_cap, uint32_t cap_idx);
};

struct dpu_hw_blk_table {
	struct list_head list;
	struct dpu_hw_blk_info *hw_blk;
};

struct dpu_res_mgr_ctx {
	struct dpu_cap dpu_cap;
	struct list_head free_pool;
	struct list_head hw_pool;
};

/**
 * dpu_res_mgr_hw_blk_list_add - add hw blk to list
 *
 * @list: list node
 */
void dpu_res_mgr_hw_blk_list_add(struct list_head *list);
/**
 * get_hw_blk - Get the hw blk object
 *
 * @blk_type: DPU_BLK_TYPE
 * @blk_id: blk id
 * @return hw object
 */
struct dpu_hw_blk *get_hw_blk(enum DPU_BLK_TYPE blk_type, uint32_t blk_id);
/**
 * dpu_res_mgr_block_alloc - allocate hw blk
 *
 * @ctx: res mgr ctx
 * @blk_node: hw blk info
 * @return 0 on success, -1 on failure
 */
int32_t dpu_res_mgr_block_alloc(struct dpu_res_mgr_ctx *ctx, struct dpu_hw_blk_info *blk_node);

/**
 * @brief Get DPU base memory resource
 *
 * @return struct dpu_iomem* Pointer to DPU memory resource structure
 */
struct dpu_iomem* get_dpu_mem(void);

/**
 * dpu_res_mgr_init - init res mgr
 *
 * @return 0 on success, -1 on failure
 */
int32_t dpu_res_mgr_init(void);

#endif
