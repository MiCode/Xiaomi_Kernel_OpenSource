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

#ifndef _DPU_IDLE_CORE_H_
#define _DPU_IDLE_CORE_H_

#include <linux/spinlock.h>
#include <linux/mutex.h>
#include <linux/workqueue.h>
#include <linux/kthread.h>
#include <drm/drm_device.h>

#include "dpu_intr_core.h"
#include "dsi_connector.h"

struct dpu_idle_ctx;
struct dpu_kms_module_param;

#define ONE_FRAME_TIME_MS 300
#define DEFAULT_IDLE_EXPIRE_FRAME_NUM 8

extern uint32_t g_idle_duration_ms;

struct dpu_idle_ops {
	/**
	 * init - init func for idle ctrl
	 * @idle_ctx: struct dpu_idle_ctx object
	 * @display_type: display type id
	 */
	int (*init)(struct dpu_idle_ctx *idle_ctx, u32 display_type);

	/**
	 * check_idle_policy - check idle policy valid
	 * cmd mode and video mode have different hw constraints in idle policy
	 * @idle_policy: idle policy
	 *
	 * Return: true for success, false for failure
	 */
	bool (*check_idle_policy)(u32 idle_policy);

	/**
	 * get_basic_policy - get basic policy
	 *
	 * Return: u32 basic_policy
	 */
	u32 (*get_basic_policy)(void);

	/**
	 * prepare - prepare idle for enter idle
	 *
	 * @idle_ctx: idle_ctx object
	 * Return: 0 on success, else on failure
	 */
	int (*prepare)(struct dpu_idle_ctx *idle_ctx);

	/**
	 * enter - enter idle status
	 *
	 * @idle_ctx: idle_ctx object
	 * Return: 0 on success, else on failure
	 */
	int (*enter)(struct dpu_idle_ctx *idle_ctx);

	/**
	 * exit - exit idle status
	 *
	 * @idle_ctx: idle_ctx object
	 */
	void (*exit)(struct dpu_idle_ctx *idle_ctx);

	/**
	 * deinit - deinit idle object
	 *
	 * @idle_ctx: struct dpu_idle_ctx object
	 * @display_type: display type id
	 */
	void (*deinit)(struct dpu_idle_ctx *idle_ctx, u32 display_type);

	/**
	 * status_dump - dump idle exception info
	 *
	 * @idle_ctx: struct dpu_idle_ctx object
	 */
	void (*status_dump)(struct dpu_idle_ctx *idle_ctx);

	/**
	 * get_avail_policy - get available idle policy array
	 *
	 * @policy: output pointer to policy array
	 * @count: output pointer to array size
	 */
	void (*get_avail_policy)(const u32 **policy, u32 *count);
};

enum idle_mode {
	IDLE_NONE                   = 0,
	IDLE_SELF_FLUSH_WITH_DSC    = BIT(0), /* self flush depends on dsc-wdma and dsc-rdma, for video panel */
	IDLE_SELF_FLUSH_WITH_GPU    = BIT(1), /* self flush depends on gpu comp video, for video panel */
	IDLE_ISR_OFF                = BIT(2), /* close first-level interrupt response */
	IDLE_MIPI_ULPS              = BIT(3), /* enter ulps between frames */
	IDLE_DSI_POWER_OFF          = BIT(4), /* dsi power off, for o3 cmd panel */
	IDLE_P0_POWER_OFF           = BIT(5),
	IDLE_P1_POWER_OFF           = BIT(6),
	IDLE_P2_POWER_OFF           = BIT(7),
	IDLE_P3_POWER_OFF           = BIT(8),
};

enum idle_restore_policy {
	IDLE_NO_NEED_RESTORE        = 0,
	IDLE_RESTORE_P0             = BIT(0),
	IDLE_RESTART_P1             = BIT(1),
	IDLE_RESTART_P2             = BIT(2),
	IDLE_RESTART_P3             = BIT(3),
	IDLE_RESTART_DSI            = BIT(4),
};

#define IDLE_RESTART_ALL_PARTIONS (IDLE_RESTORE_P0 | IDLE_RESTART_P1 | IDLE_RESTART_P2 | IDLE_RESTART_P3)

enum idle_policy_level {
	NORMAL = 0,
	BASIC,
};

enum idle_vote_type {
	IDLE_VOTE_TYPE_DSI_PRESENT,
	IDLE_VOTE_TYPE_OTHER_PRESENT,
	IDLE_VOTE_TYPE_OTHER_PIPELINE_POWERUP,
	IDLE_VOTE_TYPE_CONT_DISPLAY,
	IDLE_VOTE_TYPE_VOTE_CLK,
	IDLE_VOTE_TYPE_SUSPEND,
	IDLE_VOTE_TYPE_DP_PLUG_IN,
	IDLE_VOTE_TYPE_HW_ULPS,
	IDLE_VOTE_TYPE_SEC_PROTECT_DRM,
	IDLE_VOTE_TYPE_TUI,
	IDLE_VOTE_TYPE_AOD,
	IDLE_VOTE_TYPE_POWER_FRAME,
	IDLE_VOTE_TYPE_MIPI_FREQ,
	IDLE_VOTE_TYPE_IDLE_SET_POLICY,
	IDLE_VOTE_TYPE_VIDEO_READ_BACK,
	IDLE_VOTE_TYPE_EXCEPTION_DUMP,
	IDLE_VOTE_TYPE_FENCE_OP,
	IDLE_VOTE_TYPE_NUM,
};

static const char * const idle_vote_type_str[] = {
	"dsi_present",
	"other_present",
	"other_pipeline_powerup",
	"cont_display",
	"vote_clk",
	"suspend",
	"dp_plug_in",
	"hw_ulps",
	"sec_protect_drm",
	"tui",
	"aod",
	"power_frame",
	"mipi_freq",
	"idle_set_policy",
	"video_read_back",
	"exception_dump",
	"fence_op",
};

struct idle_trace {
	ktime_t present_time;
	u32 present_frame_no;

	ktime_t enter_time;
	u32 enter_frame_no;
	u32 enter_cnt;

	ktime_t exit_time;
};

/**
 * dpu_idle_display_info - per-display info used by idle manager
 * @is_power_on: whether this display is currently powered on
 * @feature_enable: global enable flag of idle feature
 * @conn: connector bound to this display
 * @pinfo: DSI panel/display info (valid for DSI displays)
 * @crtc: CRTC driving this display
 * @idle_policy: idle policy bitmap (enum idle_mode), this is real value
 * @idle_policy_normal: idle policy bitmap (enum idle_mode), this is normal value
 * @is_cmd_mode: whether current active panel is command mode
 * @ops: dpu_idle_ops
 * @priv: private object
 * @cur_fps: current fps of this display
 * @trace: idle trace info for debugging
 * @expire_count: atomic counter for idle expire timing
 * @restore_mode: bitmask of partitions needing restore after idle
 * @ulps_status: whether ULPS is currently active
 * @idle_work: kthread_work for idle ctrl (queued on pipe_worker, per-display)
 * @early_up_work: kthread_work for early wake-up processing (per-display)
 */
struct dpu_idle_display_info {
	bool is_power_on;
	bool feature_enable;
	struct drm_connector *conn;
	struct dsi_display_info *pinfo;
	struct drm_crtc *crtc;
	u32 idle_policy;
	u32 idle_policy_normal;
	bool is_cmd_mode;
	struct dpu_idle_ops ops;
	void *priv;

	u32 cur_fps;
	struct idle_trace trace;

	atomic_t expire_count;
	unsigned long restore_mode;

	bool ulps_status;

	struct kthread_work idle_work;
	struct kthread_work early_up_work;
};

/**
 * dpu_idle_ctx - dpu idle manager object
 *
 * @active: Indicates the current idle state, which needs to be managed by mutex_lock
 *          Set to false when entering idle and true when exiting idle
 * @vote_count: vote count for control idle entry
 * @idle_lock: mutex lock for @active
 * @need_active: used to notify the idle thread to end the
 *               idle process as soon as possible (no need lock to protect)
 * @drm_dev: drm device
 * @intr_ctx: struct dpu_intr_context
 * @power_mgr: struct dpu_power_mgr
 * @dpu_kms: point of dpu kms
 * @idle_disp_lock: mutex lock to protect display info switching/updates
 * @using_display_cnt: number of dsi displays using
 * @curr_disp_info: current display info used for idle decision and actions
 * @dsi_display_infos: per-DSI display info cache
 * @input_handler: input handler for early wake-up from idle
 * @res_info: idle resource info from uapi
 * @vsync_irq: vsync interrupt handle
 * @dsi_power_off: dsi power off or not
 */
struct dpu_idle_ctx {
	bool active;
	u32 vote_count[IDLE_VOTE_TYPE_NUM];
	struct mutex idle_lock;

	atomic_t need_active;

	struct drm_device *drm_dev;
	struct dpu_intr_context *intr_ctx;
	struct dpu_power_mgr *power_mgr;
	struct dpu_kms *dpu_kms;

	struct mutex idle_disp_lock;
	u32 using_display_cnt;
	struct dpu_idle_display_info *curr_disp_info;
	struct dpu_idle_display_info dsi_display_infos[DSI_DISPLAY_MAX];

	struct input_handler *input_handler;

	union idle_res_info res_info;

	struct dpu_irq_handle *vsync_irq;

	bool dsi_power_off;

	u64 queue_work_time;
};

struct dpu_idle_ctx *dpu_get_idle_ctx(void);

/**
 * dpu_idle_is_enable - check whether idle feature is enabled for current display
 *
 * Return true if enabled, false otherwise.
 */
bool dpu_idle_is_enable(void);

/**
 * dpu_idle_set_enable - set idle feature enable flag for all displays
 * @enable: true to enable, false to disable
 */
void dpu_idle_set_enable(bool enable);

/**
 * dpu_idle_vote_stop - exit idle status before dpu hardware operation
 *
 * @type: vote type
 */
void dpu_idle_vote_stop(enum idle_vote_type type);

/**
 * dpu_idle_vote_restart - restart idle func after dpu hardware operation
 *
 * @type: vote type
 */
void dpu_idle_vote_restart(enum idle_vote_type type);

/**
 * dpu_idle_ctx_init - init idle helper for user
 *
 * @dpu_kms: dpu_kms object
 * Return 0 on succ, else on fail
 */
int dpu_idle_ctx_init(struct dpu_kms *dpu_kms);

/**
 * dpu_idle_ctx_deinit - deinit idle helper for user
 */
void dpu_idle_ctx_deinit(void);

static inline bool is_idle_policy_valid(struct dpu_idle_ctx *idle_ctx)
{
	if (!idle_ctx->curr_disp_info)
		return false;
	return idle_ctx->curr_disp_info->ops.check_idle_policy(idle_ctx->curr_disp_info->idle_policy);
}

bool is_dpu_power_safe_with_dpu_idle(void);

/**
 * dpu_idle_set_idle_policy - set idle policy for a specific display
 * @display_type: display type id
 * @idle_policy: idle policy bitmap (enum idle_mode)
 * @is_set_normal: is need set idle_policy_normal
 */
void dpu_idle_set_idle_policy(u32 display_type, u32 idle_policy, bool is_set_normal);

/**
 * dpu_idle_ulps_exit - exit ulps when dpu is in cmd idle status
 * @display_type: display type id
 */
void dpu_idle_ulps_exit(u32 display_type);

/**
 * dpu_idle_ulps_enter - enter ulps when dpu is in cmd idle status
 * @display_type: display type id
 */
void dpu_idle_ulps_enter(u32 display_type);

void dpu_idle_prepare(struct dpu_kms_module_param *param);

void dpu_idle_finish(struct dpu_kms_module_param *param);

void dpu_idle_input_handler_register(void);

void dpu_idle_input_handler_unregister(void);

/**
 * dpu_idle_fps_update - update fps for a specific display
 * @display_type: display type id
 * @fps: new fps value
 */
void dpu_idle_fps_update(u32 display_type, u32 fps);

#endif
