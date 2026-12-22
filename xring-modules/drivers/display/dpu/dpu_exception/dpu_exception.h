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

#ifndef _DPU_EXCEPTION_H_
#define _DPU_EXCEPTION_H_

#include <linux/kthread.h>

#include "dpu_hw_parser.h"
#include "dpu_intr_core.h"
#include "dpu_hw_dfx_ops.h"
#include "dpu_hw_dmmu_tbu_ops.h"
#include "dpu_cap.h"

struct dpu_kms;
struct drm_crtc;
struct dpu_intr_context;
struct dpu_irq_handle;
struct drm_crtc_state;
struct dpu_cpu_cfg_trace;
struct dpu_virt_pipeline;
struct dsi_display;
struct drm_connector;
struct dpu_kms_module_param;

struct dpu_dbg_irq_work {
	struct dpu_kms *dpu_kms;
	struct drm_crtc *crtc;
	struct kthread_work work;
	struct kthread_work underflow_work;
	u32 wdma_dbg_irq_status;
	u32 rch_dbg_irq_status[RCH_MAX];
	u32 pslverr_status;
	u32 cmdlist_ch_clr_timeout_status;

	u64 underflow_frame_no;

	bool complete_print;
	bool complete_pslv_print;
	u32 old_rch_mask;
	u32 new_rch_mask;
	bool wb0_overflow;
	bool wb1_overflow;
	bool is_p1_rdma_irq;
	bool is_p2_rdma_irq;

	/* snapshot data */
	struct dpu_reg_snapshot *snapshot_array;
	u32 snapshot_count;
	bool snapshot_valid;

	/* tlb pa array for page table check and repair */
	u64 tlb_pa_array[DPU_MMU_NOC_DUMP_MASTER_NUM];

	/* interrupt handles */
	struct dpu_irq_handle *p1_rdma_irq;
	struct dpu_irq_handle *p2_rdma_irq;
	struct dpu_irq_handle *wb_dbg_irq;
	struct dpu_irq_handle *cmdlist_dbg_irq;
	struct dpu_irq_handle *underflow_irq;
	struct dpu_irq_handle *eof_irq;
	struct dpu_irq_handle *wb0_overflow_irq;
	struct dpu_irq_handle *wb1_overflow_irq;
	struct dpu_irq_handle *wait_tout_irq;
	struct dpu_irq_handle *pslv_dbg_irq;
};

struct dpu_pipe_dbg_ctx {
	void *input_buf[2][MAX_PLANE_ZPOS + 1];

	struct {
		u32 plane_id;
		s32 zpos;
		s32 rch_id;
		void *fb;
		void *obj0;
		void *dmabuf;
		u64 dmabuf_size;
	} input_meta[2][MAX_PLANE_ZPOS + 1];

	bool input_valid[2][MAX_PLANE_ZPOS + 1];
};

struct dpu_dbg_ctx {
	struct dpu_dbg_irq_work work_data[DPU_INTR_TYPE_MAX];
	struct dpu_hw_blk *rch_hw_blk[RCH_MAX];

	/* bit mask, see enum dpu_dma_buf_debug_type */
	u32 dma_buf_debug_type;

	struct dpu_pipe_dbg_ctx pipe_dbg_ctx[MAX_PIPELINE_COUNT];

	bool need_dump_buf[MAX_PIPELINE_COUNT];
	u32  need_dump_rch_id[MAX_PIPELINE_COUNT][RCH_MAX];

	struct dpu_cpu_cfg_trace *cpu_cfg_trace;

	u64 frame_no[MAX_PIPELINE_COUNT];
};

struct dpu_ddr_dvfsok_info {
	int irq_no;
	u32 count;
	ktime_t timestamp;
	u32 ddr_freq;
};

/**
 * dpu_freeze_current_frame - freeze current frame's setting
 * and skip all subsequent frame's configure
 * @dpu_kms: point of dpu_kms
 */
void dpu_freeze_current_frame(struct dpu_kms *dpu_kms);

/**
 * dpu_exception_recovery - do sense ctrl abnormal recovery
 * @dpu_kms: point of dpu_kms
 * @crtc_state: point of drm crtc state
 */
void dpu_exception_recovery(struct dpu_virt_pipeline *pipeline,
		struct drm_crtc_state *crtc_state);

/**
 * dpu_exception_set_rch_dump_cnt - set dump rch total count
 * @cnt: dump rch total cnt
 */
void dpu_exception_set_rch_dump_cnt(u8 cnt);

/**
 * dpu_exception_online_dbg_irq_register
 * @intr_ctx: pointer of dpu_intr_context
 */
void dpu_exception_online_dbg_irq_register(struct dpu_intr_context *intr_ctx);

/**
 * dpu_exception_cmb_dbg_irq_register
 * @intr_ctx: pointer of dpu_intr_context
 */
void dpu_exception_cmb_dbg_irq_register(struct dpu_intr_context *intr_ctx);

/**
 * dpu_exception_offline_dbg_irq_register
 * @intr_ctx: pointer of dpu_intr_context
 */
void dpu_exception_offline_dbg_irq_register(struct dpu_intr_context *intr_ctx);

/**
 * dpu_exception_online_dbg_irq_unregister
 * @intr_ctx: pointer of dpu_intr_context
 */
void dpu_exception_online_dbg_irq_unregister(struct dpu_intr_context *intr_ctx);

/**
 * dpu_exception_cmb_dbg_irq_unregister
 * @intr_ctx: pointer of dpu_intr_context
 */
void dpu_exception_cmb_dbg_irq_unregister(struct dpu_intr_context *intr_ctx);

/**
 * dpu_exception_offline_dbg_irq_unregister
 * @intr_ctx: pointer of dpu_intr_context
 */
void dpu_exception_offline_dbg_irq_unregister(struct dpu_intr_context *intr_ctx);

/**
 * dpu_exception_dbg_irq_enable
 * @param: the dpu kms module param pointer
 */
void dpu_exception_dbg_irq_enable(struct dpu_kms_module_param *param);

/**
 * dpu_exception_dbg_ctx_init
 * @dpu_kms: point of dpu_kms
 */
int dpu_exception_dbg_ctx_init(struct dpu_kms *dpu_kms);

/**
 * dpu_exception_dbg_ctx_deinit
 * @dpu_kms: point of dpu_kms
 */
void dpu_exception_dbg_ctx_deinit(struct dpu_kms *dpu_kms);

/**
 * dpu_exception_status_update
 * @kms: the pointer of dpu_kms
 * @crtc: the pointer of drm_crtc
 * @is_disp_off: power off frame flag
 */
void dpu_exception_status_update(struct dpu_kms *kms,
		struct drm_crtc *crtc, bool is_disp_off);

/**
 * dpu_subsys_reset_notify
 * @crtc: the pointer of drm_crtc
 * @display: the pointer of dsi_display
 */
void dpu_subsys_reset_notify(struct drm_crtc *crtc, struct dsi_display *display);

/**
 * dpu_video_mode_cfg_timeout_recovery
 * @crtc: the pointer of drm_crtc
 * @connector: the pointer of drm_connector
 */
void dpu_video_mode_cfg_timeout_recovery(struct drm_crtc *crtc,
		struct drm_connector *connector);

/**
 * dpu_exception_process
 * @pipeline: the pointer of virt_pipeline which is abnormal
 * @crtc: the pointer of drm_crtc
 * @crtc_state: the pointer of crtc_state
 * @display: the pointer of dsi_display
 */
void dpu_exception_process(struct dpu_virt_pipeline *pipeline,
		struct drm_crtc *crtc,
		struct drm_crtc_state *crtc_state,
		struct dsi_display *display);

/**
 * dpu_update_cfg_timeout_count - update cfg timeout count
 * @new_crtc_state: the new crtc state pointer
 * @crtc: the crtc pointer
 * @is_timeout: is cfg done timeout or not
 */
void dpu_update_cfg_timeout_count(struct drm_crtc_state *new_crtc_state,
		struct drm_crtc *crtc, bool is_timeout);

/**
 * dump_timeline_dfx_info - dump recorded timestamp
 * @data: pointer of certain pipeline
 */
void dump_timeline_dfx_info(void *data);

/**
 * dpu_exception_set_hw_hang - set virt pipeline hw hang state
 * @pipeline: the virt pipeline pointer
 */
void dpu_exception_set_hw_hang(struct dpu_virt_pipeline *pipeline);

/**
 * is_dpu_exception_hw_hang - whether dpu hw is hang or not
 *
 * Return: ture on hw hang, false on not hang
 */
bool is_dpu_exception_hw_hang(struct dpu_virt_pipeline *pipeline);

/**
 * dpu_exception_update_state - update dpu exception state after hw cfg done
 * @pipeline: the virt pipeline pointer
 * @crtc_state: the drm crtc state pointer
 */
void dpu_exception_update_state(struct dpu_virt_pipeline *pipeline,
		struct drm_crtc_state *crtc_state);

/**
 * dpu_exception_register_irqs - register all exception IRQ handlers
 * @dpu_kms: the dpu kms pointer
 *
 * Called once during driver init. Only adds handlers to linked lists, no HW access.
 */
void dpu_exception_register_irqs(struct dpu_kms *dpu_kms);

/**
 * dpu_exception_enable_irqs - enable/disable exception IRQ handlers
 * @intr_type: the interrupt pipe type
 * @enable: true to enable, false to disable
 */
void dpu_exception_enable_irqs(enum dpu_intr_type intr_type, bool enable);

/**
 * dpu_dvfs_ok_init - dvfs ok init
 * @drm_dev: the drm dev pointer
 */
int dpu_dvfs_ok_init(struct dpu_kms *dpu_kms);

/**
 * dpu_dvfs_ok_deinit - dvfs ok deinit
 * @drm_dev: the drm dev pointer
 */
int dpu_dvfs_ok_deinit(struct dpu_kms *dpu_kms);

/**
 * dpu_ddr_dvfs_ok_dump - dump ddr dvfs ok status
 */
void dpu_ddr_dvfs_ok_dump(struct dpu_ddr_dvfsok_info *ddr_dvfsok_info);

void dpu_dbg_irq_register(struct dpu_intr_context *intr_ctx,
	struct dpu_dbg_irq_work *irq_work);

void dpu_dbg_irq_enable(struct dpu_dbg_irq_work *irq_work,
	enum dpu_intr_type intr_type, bool enable);

void dpu_dfx_irq_handler(struct dpu_intr_pipe *intr_pipe,
		struct dpu_irq_handler *handler);

void dbg_pslv_irq_enable(struct dpu_kms *dpu_kms,
		struct drm_crtc *crtc);

void dbg_pslv_irq_disable(struct drm_crtc *crtc, enum dpu_intr_type intr_type);

void dbg_pslv_irq_clear(struct drm_crtc *crtc, enum dpu_intr_type intr_type);

void dpu_kms_clear_screen_with_bg_color(struct dpu_virt_pipeline *virt_pipe,
		struct drm_crtc_state *crtc_state);

bool dpu_check_cfg_rdy_hw_status(struct dpu_virt_pipeline *virt_pipe);

bool dpu_check_hw_state_need_recovery(struct dpu_virt_pipeline *virt_pipe,
		struct drm_crtc_state *crtc_state);

struct dpu_dbg_ctx *get_dpu_dbg_ctx(void);
void dpu_dfx_underflow_irq_handler(struct dpu_intr_pipe *intr_pipe,
		struct dpu_irq_handler *handler);

u32 dpu_get_ddr_temperature_max_vote(void);

/**
 * dpu_exception_trigger_recovery - manually trigger exception recovery
 * @kms: pointer of dpu_kms
 * @pipe_id: pipeline index
 */
void dpu_exception_trigger_recovery(struct dpu_kms *kms, u32 pipe_id);

void dpu_writeback_timeout_clear(struct dpu_virt_pipeline *pipeline,
		struct drm_connector *connector);

#endif
