/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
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

#ifndef _DPU_VIRT_PIPE_H_
#define _DPU_VIRT_PIPE_H_

#include <linux/workqueue.h>
#include <linux/wait.h>
#include <linux/atomic.h>
#include <linux/ktime.h>
#include <linux/mutex.h>
#include <linux/sched.h>
#include <linux/kthread.h>

#include "dpu_hw_rch_top.h"
#include "dpu_hw_rch.h"
#include "dpu_hw_common.h"
#include "dpu_hw_scene_ctl.h"
#include "dpu_hw_ctl_top.h"
#include "dpu_timeline.h"
#include "dpu_isr.h"
#include "dpu_power_mgr.h"
#include "dpu_pre_color.h"

#define CONNECTOR_DISABLING	0
#define CONNECTOR_ENABLING	1
#define CONNECTOR_UNCHANGED	2

static inline u8 __is_connector_state_changed(struct drm_atomic_state *state,
		struct drm_crtc_state *new_crtc_state,
		struct drm_connector *connector)
{
	struct drm_connector_state *old_state, *new_state;

	if (!connector)
		return CONNECTOR_UNCHANGED;

	old_state = drm_atomic_get_old_connector_state(state, connector);
	new_state = drm_atomic_get_new_connector_state(state, connector);
	if (!old_state || !new_state) {
		DPU_DEBUG("NULL PTR. %pK %pK\n", old_state, new_state);
		return CONNECTOR_UNCHANGED;
	}

	if (old_state->crtc != new_state->crtc)
		return !!new_state->crtc;
	else if (new_crtc_state->active_changed)
		return new_crtc_state->active;
	else
		return CONNECTOR_UNCHANGED;
}

struct dpu_kms_connector_iter {
	u32 mask;
	u8 enabling;
};

/**
 * for_each_state_changed_connector_per_crtc - iterate the all state changed
 * (active state, connect state, and so on) connector per crtc by crtc old new state
 * @connector: drm connector pointer for each connector instance
 * @state: drm atomic state pointer
 * @old_state: drm crtc old state pointer
 * @new_state: drm crtc new state pointer
 * @iter: the variable of struct dpu_kms_connector_iter
 *
 * Note: internal macro function, do not move it outside of this file
 */
#define for_each_state_changed_connector_per_crtc(connector, state, old_state, new_state, iter) \
	for (iter.mask = old_state->connector_mask | new_state->connector_mask, \
		connector = __find_connector(state->dev, &iter.mask); \
		likely(connector) && (iter.enabling = __is_connector_state_changed(state, new_state, connector)), \
		connector; connector = __find_connector(state->dev, &iter.mask)) \
		for_each_if(iter.enabling != CONNECTOR_UNCHANGED)

/**
 * dpu_virt_pipe_running_state - dpu virt pipe running state
 * @DPU_VIRT_PIPELINE_DONE: isnt running
 * @DPU_VIRT_PIPELINE_RUN: is running
 */
enum dpu_virt_pipe_running_state {
	DPU_VIRT_PIPELINE_DONE = 0,
	DPU_VIRT_PIPELINE_RUN,
};

/**
 * dpu_virt_pipe_state - the virt pipe state struct
 * @old_plane_mask: the old plane mask
 * @new_plane_mask: the new plane mask
 * @old_frame_num: the old frame num
 * @new_frame_num: the new frame num
 * @old_active: the old frame active state
 * @new_active: the new frame active state
 * @need_enable_crtc: the new frame need enable crtc or not
 * @need_disable_crtc: the new frame need disable crtc or not
 * @active_changed: the new frame active changed or not
 * @old_vrefresh_rate: the old refresh rate
 * @old_connector_mask: the old frame connector mask
 * @new_vrefresh_rate: the new refresh rate
 * @new_connector_mask: the new frame connector mask
 * @mode_changed: the new frame mode changed or not
 * @partial_update: the new frame partial update enable or not
 * @old_height: the old frame height
 * @new_height: the new frame height
 * @rch_mask: the new frame rch mask
 * @rch_top: the pointer or rch top, used for dfx
 * @rch: the pointer of rch, used for dfx
 * @dscw_dd_en: the dscw dd enable or not
 * @dscw_dd_slice_id: the dscw dd slice id
 */
struct dpu_virt_pipe_state {
	/* plane state */
	u32 old_plane_mask;
	u32 new_plane_mask;

	u64 old_frame_num;
	u64 new_frame_num;

	/* crtc state */
	u32 old_active;
	u32 new_active;
	bool need_enable_crtc;
	bool need_disable_crtc;
	u32 active_changed;

	/* connector state */
	u32 old_vrefresh_rate;
	u32 old_connector_mask;

	u32 new_vrefresh_rate;
	u32 new_connector_mask;
	u32 mode_changed;

	bool partial_update;
	u32 old_height;
	u32 new_height;

	u32 rch_mask;
	struct dpu_hw_rch_top *rch_top[RCH_TOP_MAX];
	struct dpu_hw_rch *rch[RCH_MAX];
	struct dpu_pre_color_hw_blks prepq[RCH_MAX];

	u8 dscw_dd_en;
	u8 dscw_dd_slice_id;

	int present_timestamp;
};

/**
 * dpu_power_ctrl - dpu power ctrl struct
 * @lowpower_ctrl: the display's lowpower switch information, see enum DPU_LP_CTRL bit filed
 * @crtc: the display's drm crtc
 * @desired_power_mask: the display's desired power mask
 * @actual_power_mask: the display's actual power mask at this time
 * @frame_power_mask: support frame power ctrl partition mask
 * @frame_ctrl_enabled: whether frame power ctrl is enabled or not
 * @need_restore: when the frame need to disable frame power ctrl, need restore regs
 *    to make sure hw work normally
 * @current_refresh_rate: current primary display refresh rate
 * @power_up_timeout: indicate whether dpu power up late or not
 * @pwup_irq: power-up interrupt handle
 * @pwdn_irq: power-down interrupt handle
 * @frame_power_max_refresh_rate: max refresh rate that can enable frame power ctrl
 * @hw_ulps_max_refresh_rate: max refresh rate of hw ulps
 * @power_up_work: the work for the bottom half of the power-on interrupt
 * @power_down_work: the work for the bottom half of the power-down interrupt
 * @lock: the lock to protect power ctrl flow
 * @client: dpu power client point
 */
struct dpu_power_ctrl {
	u32 lowpower_ctrl;
	struct drm_crtc *crtc;

	u32 desired_power_mask;
	u32 actual_power_mask;
	u32 frame_power_mask;
	bool frame_ctrl_enabled;

	atomic_t need_restore;
	u32 current_refresh_rate;
	atomic_t power_up_timeout;

	struct dpu_irq_handle *pwup_irq;
	struct dpu_irq_handle *pwdn_irq;

	u32 frame_power_max_refresh_rate;
	u32 hw_ulps_max_refresh_rate;

	struct kthread_work power_up_work;
	struct kthread_work power_down_work;

	/* protect mask */
	struct mutex lock;
	struct dpu_power_client *client;
};

/**
 * dpu_power_state - dpu power state
 * @dpu_need_power_on: need power on dpu
 * @dpu_need_power_off: need power off dpu
 * @dsi_need_power_on: need power on dsi, it's always false when dp/wb
 * @dsi_need_power_off: need power off dsi, it's always false when dp/wb
 * @dsi_panel_need_power_on: need power on dsi panel, it's always false when dp/wb
 * @dsi_panel_need_power_off: need power off dsi panel, it's always false when dp/wb
 */
struct dpu_power_state {
	bool dpu_need_power_on;
	bool dpu_need_power_off;
	bool dsi_need_power_on;
	bool dsi_need_power_off;
	bool dsi_panel_need_power_on;
	bool dsi_panel_need_power_off;
};

struct dpu_commit_ctx {
	/* the commit related task data */
	struct task_struct *commit_task;
	struct kthread_worker commit_worker;
	struct kthread_work commit_work;

	struct task_struct *pipe_task;
	struct kthread_worker pipe_worker;

	/* the commit private data */
	struct drm_atomic_state *state;
	u32 commit_flag;
	struct mutex commit_lock;

	/* pre virtual pipeline need have own struct */
	struct dpu_isr isr;
	struct dpu_timeline present_timeline;
	struct dpu_timeline release_timeline;

	u64 ctx_frame_no;
};

/**
 * dpu_virt_pipeline - dpu virtual pipeline structure
 * @index: the index of virt pipeline
 * @dpu_kms: backpointer to the dpu_kms
 * @hw_sence_ctl: the hardware block pointer of scene control
 * @hw_ctl_top: the hw ctrl top pointer
 * @hw_tmg_id: the id of hardware tmg
 * @crtc: the crtc bind to the virt pipe
 * @dp_connector: the dp connector bind to the virt pipe
 * @dsi_connector: the dsi connector bind to the virt pipe
 * @wb_connector: the wb connector bind to the virt pipe
 * @is_primary_display: whether current display is primary display
 * @is_wb_connector: whether current display is writeback
 * @is_clone_mode: whether current display is in clone mode
 * @is_offline: whether current display is offline display
 * @is_policy_offline: whether current display is offline display for offline policy
 * @wb_id: the wb id bind to the virt pipe
 * @sw_clear_flag: the flag represent that sw clr is done
 * @updt_en: thg flag represent whether new frame is cfg ready
 * @init_en: the flag used for cmdlist init mode
 * @need_trigger: current frame need trigger or not
 * @delay_mount_connector: scence ctrl need mount after active change
 * @sw_start_flag: the flag represent current frame is first frame, need do sw start
 * @sw_start_frame_no: the frame number of sw start
 * @sw_start_time: the timestamp of sw start
 * @underflow_flag: frm_timing_underflow intr event flag
 * @wait_tout_flag: the wait data timeout flag
 * @hw_hang: dpu hw hang, need do exception recovery
 * @vstart_flag: tmg_vactive_start intr event flag
 * @vstart_wq: tmg_vactive_start event wait queue head
 * @vsync_flag: tmg_vsync intr event flag
 * @cfg_done_flag: cfg rdy clr intr event flag or wb done intr event flag
 * @wb_clr_flag: unmount wb mixer cfg_rdy_clr when wb done
 * @cfg_done_wq: cfg rdy clr event wait queue head
 * @async_off_done: completion of async power off done
 * @post_pipe_crc_value: crc dump value
 * @commit_ctx: the info of commit_work
 * @power_state: the power state of display
 * @power_ctrl: the power ctrl struct for the virt pipe
 * @cfg_timestamp: the sw both cfg rdy timestamp
 * @frame_duration_ms: frame configuration waiting time
 * @cmdlist_frame_id: cmdlist frame id for pipeline
 * @actived_cmdlist_frame_id: actived cmdlist frame id for pipeline
 * @vsync_intr_id: the pipe vsync intr id
 * @eof_intr_id: the pipe eof intr id
 * @cfg_rdy: the pipe cfg rdy clr intr id
 * @cfg_win_start_intr_id: the pipe cfg win start intr id
 * @vact_st_intr_id: the pipe vact start intr id
 * @dd_frame_done_intr_id: the pipe dd frame done intr id
 * @dd_overflow_intr_id: the pipe dd overflow intr id
 * @wb0_done_intr_id: the pipe wb0 done intr id
 * @wb1_done_intr_id: the pipe wb1 done intr id
 * @underflow_hw_intr_id: intr hw id of underflow
 * @working_state: working sw configuration
 * @pending_state: pending sw configuration
 *
 */
struct dpu_virt_pipeline {
	int index;
	struct dpu_kms *dpu_kms;
	struct dpu_hw_scene_ctl *hw_scene_ctl;
	struct dpu_hw_ctl_top *hw_ctl_top;
	int hw_tmg_id;

	struct drm_crtc *crtc;
	struct drm_connector *dp_connector;
	struct drm_connector *dsi_connector;
	struct drm_connector *wb_connector;

	bool is_dsi_display;
	bool is_primary_display;
	bool is_wb_connector;
	bool is_clone_mode;
	bool is_policy_offline;
	bool is_hwblur_offline;
	bool is_offline;
	int wb_id;

	bool sw_start_flag;
	u32 sw_start_frame_no;
	ktime_t sw_start_time;
	bool updt_en;
	bool init_en;
	bool need_trigger;

	bool delay_mount_connector;
	bool sw_clear_flag;

	atomic_t underflow_flag;
	atomic_t wait_tout_flag;
	atomic_t hw_hang;

	atomic_t vstart_flag;
	wait_queue_head_t vstart_wq;

	atomic_t vsync_flag;
	atomic_t cfg_done_flag;
	atomic_t wb_clr_flag;
	wait_queue_head_t cfg_done_wq;
	struct completion async_off_done;

	u32 post_pipe_crc_value;
	struct dpu_commit_ctx commit_ctx;

	struct dpu_power_state power_state;
	struct dpu_power_ctrl power_ctrl;

	ktime_t underflow_ts;
	ktime_t cfg_timestamp;
	u32 frame_duration_ms;

	s64 cmdlist_frame_id;
	s64 actived_cmdlist_frame_id;

	enum dpu_intr_type intr_type;
	int underflow_hw_intr_id;

	/* per-pipeline IRQ handles */
	struct dpu_irq_handle *vsync_irq;
	struct dpu_irq_handle *eof_irq;
	struct dpu_irq_handle *cfg_rdy_irq;
	struct dpu_irq_handle *cfg_win_start_irq;
	struct dpu_irq_handle *vact_st_irq;
	struct dpu_irq_handle *dd_frame_done_irq;
	struct dpu_irq_handle *dd_overflow_irq;
	struct dpu_irq_handle *wb0_done_irq;
	struct dpu_irq_handle *wb1_done_irq;

	struct dpu_virt_pipe_state working_state;
	struct dpu_virt_pipe_state pending_state;

	u64 commit_timestamp[DPU_TIMELINE_DEBUG_COUNT];
	u64 commit_frame_no[DPU_TIMELINE_DEBUG_COUNT];
	u8 commit_idx;

	u64 commit_work_start_timestamp[DPU_TIMELINE_DEBUG_COUNT];
	u64 commit_work_start_frame_no[DPU_TIMELINE_DEBUG_COUNT];
	u8 commit_work_start_idx;

	u64 commit_work_timestamp[DPU_TIMELINE_DEBUG_COUNT];
	u64 commit_work_frame_no[DPU_TIMELINE_DEBUG_COUNT];
	u8 commit_work_idx;

	u64 cfg_rdy_clr_timestamp[DPU_TIMELINE_DEBUG_COUNT];
	u64 cfg_rdy_clr_frame_no[DPU_TIMELINE_DEBUG_COUNT];
	u8 cfg_rdy_clr_idx;
};

/**
 * need_init_en - check need use cmdlist do hw init or not
 * @virt_pipe: the virt pipeline pointer
 * @new_state: the new crtc state pointer
 *
 * Return: true for need, false for not need
 */
bool need_init_en(struct dpu_virt_pipeline *virt_pipe, struct drm_crtc_state *new_state);

/**
 * need_cfg_rdy_update - check need do hw trigger or not
 * @virt_pipe: the virt pipeline pointer
 * @old_state: the old crtc state pointer
 * @new_state: the new crtc state pointer
 *
 * Return: true for need trigger, false for not need
 */
bool need_cfg_rdy_update(struct dpu_virt_pipeline *virt_pipe,
		struct drm_crtc_state *old_state,
		struct drm_crtc_state *new_state);

/**
 * need_enable_update - need send data to tmg or not
 * @new_state: the new crtc state pointer
 *
 * Return: true for need sned out data, false for not need
 */
bool need_enable_update(struct drm_crtc_state *new_state);

/**
 * need_restart_dpu_display - need restart dpu display or not, like first frame, exit idle frame etc
 * @dpu_kms: the dpu_kms pointer
 * @virt_pipeline: the virt pipeline pointer
 * @crtc: the crtc pointer
 * @old_state: the old_state pointer
 * @new_state: the new state pointer
 *
 * Return: true for need restart, false for not need
 */
bool need_restart_dpu_display(struct dpu_kms *dpu_kms,
		struct dpu_virt_pipeline *virt_pipeline,
		struct drm_crtc *crtc,
		struct drm_crtc_state *old_state,
		struct drm_crtc_state *new_state);

struct dpu_virt_pipeline *to_dpu_virt_pipe(struct drm_crtc *crtc);

/**
 * dpu_virt_pipe_rch_update - update dfx info
 * @pipeline: the virt pipeline pointer
 * @hw_rch: the hw_rch pointer
 * @hw_rch_top: the hw_rch_top pinter
 *
 */
void dpu_virt_pipe_rch_update(struct dpu_virt_pipeline *pipeline,
		struct dpu_hw_rch *hw_rch,
		struct dpu_hw_rch_top *hw_rch_top);

/**
 * dpu_virt_pipe_prepq_update - update dfx prepq info
 * @pipeline: the virt pipeline pointer
 * @color: the plane_color pinter
 * @rch_id: the rch id
 *
 */
void dpu_virt_pipe_prepq_update(struct dpu_virt_pipeline *pipeline,
		struct plane_color *color,
		u32 rch_id);

/**
 * dpu_virt_pipe_rch_mask_update - update rch mask for pipeline state
 * @pipeline: the virt pipeline pointer
 * @rch_mask: the new rch_mask of current frame
 */
void dpu_virt_pipe_rch_mask_update(struct dpu_virt_pipeline *pipeline,
		u32 rch_mask);

/**
 * dpu_virt_pipe_state_clear - clear pending state
 * @pipeline: the virt pipeline pointer
 */
void dpu_virt_pipe_state_clear(struct dpu_virt_pipeline *pipeline);

/**
 * dpu_virt_pipe_state_swap - swap pending and working state of virt pipeline
 * @pipieline: the virt pipeline pointer
 */
void dpu_virt_pipe_state_swap(struct dpu_virt_pipeline *pipeline);

/**
 * dpu_virt_pipe_partial_cfg_update - update partial update cfg info
 * @pipeline: the virt pipeline pointer
 * @old_height: the old frame height
 * @new_height: the new frame height
 */
void dpu_virt_pipe_partial_cfg_update(struct dpu_virt_pipeline *pipeline,
		u32 old_height,
		u32 new_height);

/**
 * dpu_virt_pipe_update_info - get new frame commit info to virt pipeline
 * @param: the dpu kms module param pointer
 */
void dpu_virt_pipe_update_info(struct dpu_kms_module_param *param);

/**
 * dpu_virt_pipe_update_info_late - some commit info can only be obtained after post commit,
 *  like sw start depends on delay mount, need trigger depends on wb commit
 * @param: the dpu kms module param pointer
 */
void dpu_virt_pipe_update_info_late(struct dpu_kms_module_param *param);

/**
 * dpu_virt_pipe_update_irq_state - upadte virt pipe irqs
 * @param: the dpu kms module param pointer
 * @before_cfg_done: the caller's stage, before cfg done or after
 */
void dpu_virt_pipe_update_irq_state(struct dpu_kms_module_param *param,
		bool before_cfg_done);

/**
 * dpu_virt_pipe_register_irqs - register IRQ handlers for one pipeline
 * @dpu_kms: the dpu kms pointer
 * @pipeline: the pipeline to register IRQs for
 *
 * Called per-pipeline during driver init (after intr_ctx is created).
 * Only adds handlers to linked lists, does NOT enable HW interrupts.
 */
void dpu_virt_pipe_register_irqs(struct dpu_kms *dpu_kms,
		struct dpu_virt_pipeline *pipeline);

/**
 * dpu_virt_pipe_sw_start_dump - dump sw_start trace info of a pipeline
 * @pipeline: the virt pipeline pointer
 */
void dpu_virt_pipe_sw_start_dump(struct dpu_virt_pipeline *pipeline);

/**
 * dpu_handle_expect_present_time - wait until expected present time if needed
 * @param: the dpu kms module param
 */
int dpu_handle_expect_present_time(struct dpu_kms_module_param *param);

#endif
