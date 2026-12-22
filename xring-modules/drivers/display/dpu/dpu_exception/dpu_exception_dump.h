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

#ifndef _DPU_EXCEPTION_DUMP_H_
#define _DPU_EXCEPTION_DUMP_H_

#include <drm/drm_atomic.h>
#include <drm/drm_crtc.h>

#include "dpu_virt_pipe.h"
#include "dpu_crtc.h"
#include "dpu_kms.h"
#include "dksm_iommu.h"
#include "dpu_exception.h"

#define DUMP_RCH_CNT 20
#define DUMP_DMA_BUF_FILE_MAX_NUM   1000

enum dump_frame {
	PREV_FRAME = 0,
	CURR_FRAME = 1,
	PREV_AND_CURR = 2,
};

enum dpu_dma_buf_debug_type {
	DPU_DMA_BUF_DEBUG_NONE = 0,
	DPU_DMA_BUF_BIT_CHECK_AFTER_ACQUIRE_FENCE = BIT(0),
	DPU_DMA_BUF_DUMP_TO_FILE_WITH_AFBC_DEC_ERR = BIT(1),
};

enum dpu_hw_cfg_dump_type {
	NORMAL_DUMP = 0,
	UNDERFLOW_DUMP,
	RECOVERY_DUMP,
	NOC_DUMP,
	DBG_IRQ_DUMP,
	SNAPSHOT_DUMP,
};

static inline void dpu_kms_hw_regs_dump_to_file(struct dpu_virt_pipeline *pipeline,
		struct dpu_crtc_state *dpu_crtc_state, enum dump_frame frame,
		enum dpu_hw_cfg_dump_type type)
{
}

static inline void dpu_kms_hw_rch_dump_to_file(struct dpu_virt_pipeline *pipeline,
		struct dpu_crtc_state *dpu_crtc_state, enum dump_frame frame,
		enum dpu_hw_cfg_dump_type type)
{
}

static inline void dpu_dma_buf_debug_begin(struct dpu_commit_ctx *commit_ctx,
		struct drm_atomic_state *state)
{
}

static inline void dpu_dma_buf_debug_end(struct dpu_commit_ctx *commit_ctx,
		struct drm_atomic_state *state)
{
}

static inline void dpu_dump_dma_buf_to_file(struct dpu_dbg_ctx *dbg_ctx,
		struct dma_buf *dmabuf, const char *filename)
{
}

static inline void dpu_dump_iova_dom_to_file(struct iova_domain *iova_dom,
		u64 frame_no, u64 ts_top, u32 tbu_id)
{
}

static inline void dpu_dump_tlb_page_to_file(phys_addr_t tlb_pa,
		u64 frame_no, u64 ts_top, u32 tbu_id)
{
}

static inline void dpu_mem_bill_dump_to_file(u64 frame_no, u64 ts_top)
{
}

static inline void dpu_hw_snapshot_capture(struct dpu_dbg_irq_work *work,
		struct dpu_hw_dfx *hw_dfx)
{
}

static inline void dpu_kms_hw_snapshot_dump_to_file(struct dpu_dbg_irq_work *work,
		struct dpu_virt_pipeline *pipeline,
		struct dpu_crtc_state *dpu_crtc_state,
		enum dpu_hw_cfg_dump_type type)
{
}

void dpu_encoder_status_dump(struct dpu_virt_pipeline *pipeline,
		struct drm_crtc_state *crtc_state);

void dpu_hw_status_dump(struct dpu_virt_pipeline *pipeline,
		struct drm_crtc_state *crtc_state);

void dpu_send_exception_dump_event(struct drm_crtc *crtc);

void dpu_frame_info_dump(struct dpu_virt_pipeline *pipeline,
		struct drm_crtc_state *crtc_state);

void dpu_core_perf_dump(struct dpu_kms *dpu_kms);

void dpu_dvfs_status_dump(struct dpu_kms *dpu_kms);

void dpu_exception_dump(struct dpu_virt_pipeline *pipeline,
		struct drm_crtc_state *crtc_state);

#endif
