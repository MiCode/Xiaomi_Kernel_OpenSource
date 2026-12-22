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

#ifndef _DPU_KMS_H_
#define _DPU_KMS_H_

#include <linux/kernel.h>
#include <linux/spinlock.h>
#include <linux/kthread.h>
#include <drm/drm_device.h>
#include <drm/drm_crtc.h>
#include <drm/drm_mode_object.h>
#include "dpu_drv.h"
#include "dpu_cap.h"
#include "dpu_res_mgr.h"
#include "dpu_intr_core.h"
#include "dpu_hw_rch.h"
#include "dpu_idle_helper.h"
#include "dpu_core_perf.h"
#include "dpu_tui.h"
#include "dpu_timeline.h"
#include "dpu_isr.h"
#include "dpu_virt_pipe.h"
#include "dpu_platform_info.h"

#define COPY_FD_TO_USER(user_ptr_val, fd) \
	copy_to_user(u64_to_user_ptr(user_ptr_val), fd, sizeof(int))

struct dpu_kms;
struct dpu_virt_pipeline;
struct dpu_commit_ctx;

#define DPU_KMS_MODULE_ENTRY(_func, _stage) \
{ \
	.name = #_func, \
	.execute = _func, \
	.stage = _stage, \
}

struct dpu_kms_module_param {
	struct dpu_virt_pipeline *virt_pipe;
	struct drm_atomic_state *state;
	struct drm_crtc_state *old_state;
	struct drm_crtc_state *new_state;
	struct drm_crtc *crtc;
};

enum dpu_kms_stage_type {
	DPU_KMS_STAGE_PREPARE,
	DPU_KMS_STAGE_COMMIT,
	DPU_KMS_STAGE_FINISH,
	DPU_KMS_STAGE_MAX
};

static inline const char *dpu_kms_stage_type_name(enum dpu_kms_stage_type type)
{
	switch (type) {
	case DPU_KMS_STAGE_PREPARE:
		return "PREPARE";
	case DPU_KMS_STAGE_COMMIT:
		return "COMMIT";
	case DPU_KMS_STAGE_FINISH:
		return "FINISH";
	default:
		return "UNKNOWN";
	}
}

typedef void (*dpu_kms_module_func_t)(struct dpu_kms_module_param *param);

struct dpu_kms_module {
	const char *name;
	dpu_kms_module_func_t execute;
	enum dpu_kms_stage_type stage;
	struct list_head list;
};

/* callback function info structure for every pipeline component */
struct dpu_pipe_cb_info {
	void *data;
	void (*commit)(struct drm_atomic_state *state, void *data);
	struct list_head list;
};

/**
 * dpu_virt_ctrl - dpu virtual controller structure
 * @hw_ctl_top: the hardware block pointer of control top
 * @intr_ctx: the interrupt context pointer
 * @hw_wb_top: the hardware block pointer of wb top
 */
struct dpu_virt_ctrl {
	struct dpu_hw_ctl_top *hw_ctl_top;
	struct dpu_intr_context *intr_ctx;
	struct dpu_hw_wb_top *hw_wb_top;
	struct dpu_hw_outctrl_pre_cmps_special *hw_pre0_cmps0;
	struct dpu_hw_outctrl_pre_cmps_special *hw_pre1_cmps1;
	struct dpu_hw_outctrl_pre_cmps_special *virt_hw_pre0_cmps0;
	struct dpu_hw_outctrl_pre_cmps_special *virt_hw_pre1_cmps1;
	struct dpu_hw_lpctrl *hw_lpctrl;
	struct dpu_hw_lpctrl *virt_hw_lpctrl;
	struct dpu_hw_dfx *hw_dfx;
};

/* the supported callback functions of dpu kms */
struct dpu_kms_funcs {
	/**
	 * init - initialize the dpu kms resources
	 * @dpu_kms: pointer of dpu_kms
	 *
	 * Return: zero on success, -ERRNO on failure
	 */
	int (*init)(struct dpu_kms *dpu_kms);

	/**
	 * deinit - de-initialize the dpu kms resources
	 * @dpu_kms: pointer of dpu_kms
	 */
	void (*deinit)(struct dpu_kms *dpu_kms);

	/**
	 * check - check the dpu kms data before do preparation
	 * @dpu_kms: pointer of dpu_kms
	 * @state: pointer of the current atomic state
	 * Return: zero on success, -ERRNO on failure
	 */
	int (*check)(struct dpu_kms *dpu_kms,
			struct drm_atomic_state *state);

	/**
	 * prepare - prepare dpu kms data before atomic commit
	 * @dpu_kms: pointer of dpu_kms
	 * @state: pointer of the current atomic state
	 */
	void (*prepare)(struct dpu_kms *dpu_kms,
			struct drm_atomic_state *state);

	/**
	 * pre_commit - commit dpu kms data before plane/crtc commit
	 * @dpu_kms: pointer of dpu_kms
	 * @state: pointer of the current atomic state
	 */
	void (*pre_commit)(struct dpu_kms *dpu_kms,
			struct drm_atomic_state *state);

	/**
	 * post_commit - commit dpu kms data after plane/crtc commit
	 * @dpu_kms: pointer of dpu_kms
	 * @state: pointer of the current atomic state
	 */
	void (*post_commit)(struct dpu_kms *dpu_kms,
			struct drm_atomic_state *state);

	/**
	 * finish - finish dpu kms committing
	 * @dpu_kms: pointer of dpu_kms
	 * @state: pointer of the current atomic state
	 */
	void (*finish)(struct dpu_kms *dpu_kms,
			struct drm_atomic_state *state);

	/**
	 * wait_for_hw_cfg_done - waiting for last configure take effect
	 * @dpu_kms: pointer of dpu_kms
	 * @state: pointer of the current atomic state
	 */
	void (*wait_for_hw_cfg_done)(struct dpu_kms *dpu_kms,
			struct drm_atomic_state *state);

	/**
	 * handle_intr_events - handle for cfg ready clear interrupt
	 * @dpu_kms: pointer of dpu_kms
	 * @crtc: pointer to drm crtc
	 * @intr_id: interrupt id
	 */
	void (*handle_intr_events)(struct dpu_kms *dpu_kms,
			struct drm_crtc *crtc, u32 intr_id);

	/**
	 * enable_event - enable kms event
	 * @dpu_kms: pointer of dpu_kms
	 * @obj: drm obj of crtc, plane, or connector
	 * @event_type: event in enum dpu_drm_event_type
	 * @enable: true for enabling event, or false for disabling event
	 */
	int (*enable_event)(struct dpu_kms *dpu_kms,
			struct drm_mode_object *obj,
			u32 event_type, bool enable);

	/**
	 * process_fences - prepare out-fence
	 * @crtc_state: pointer of the current atomic crtc state
	 * @commit_ctx: commit context info with fence timeline
	 * Return: zero on success, -ERRNO on failure
	 */
	int (*process_fences)(struct drm_crtc_state *crtc_state,
			struct dpu_commit_ctx *commit_ctx);
};

/**
 * dpu_kms_platform_ops - dpu platform fops
 * sw_init - do chip sw init in dpu_kms_res_init stage
 * sw_deinit - do chip sw deinit
 */
struct dpu_kms_platform_ops {
	int (*sw_init)(struct dpu_kms *dpu_kms);
	void (*sw_deinit)(struct dpu_kms *dpu_kms);
};

/**
 * dpu_kms - the dpu kms structure
 * @drm_dev: the parent drm device pointer
 * @res_mgr_ctx: the resource manager context pointer
 * @virt_ctrl: the virtual ctrl instance
 * @virt_pipeline: the virtual pipeline instance
 * @pre_commit_cb_list: the pre-commit callback function list
 * @post_commit_cb_list: the post-commit callback function list
 * @modules: the kms modules for commit tail each stage: prepare, commit, finish
 * @lock: the spinlock for protecting dpu kms resources
 * @funcs: the supported functions for dpu kms
 * @flow_ctrl: the dpu flow control pointer
 * @power_mgr: the dpu power manager pointer
 * @color: the global private color instance
 * @idle_ctx: the idle context pointer
 * @core_perf: the dpu core perforcemance context pointer
 * @ddr_dvfsok_info: ddr dvfsok info pointer
 * @crc_dump_enable: to enable crc dump
 * @dpu_in_exceptional_state: dpu hardware is in exceptional state
 * @auto_recovery_en: switch for exception recovery when the
 *                         dpu works abnormally
 * @flush_bg_at_recovery: flush background color at recovery stage or not
 * @dbg_ctx: the dpu_dbg_ctx pointer
 * @suspend_state: save dpu state at pm suspend, restore at pm resume
 * @platform_ops: the dpu kms platform ops
 * @reset_ctrl_display_id: the display id need to reset ctrl
 */
struct dpu_kms {
	struct drm_device *drm_dev;

	struct dpu_res_mgr_ctx *res_mgr_ctx;

	struct dpu_virt_ctrl virt_ctrl;
	struct dpu_virt_pipeline *virt_pipeline;
	struct list_head pre_commit_cb_list;
	struct list_head post_commit_cb_list;
	struct list_head modules[DPU_KMS_STAGE_MAX];

	struct dpu_kms_funcs *funcs;

	struct dpu_flow_ctrl *flow_ctrl;

	struct dpu_power_mgr *power_mgr;

	struct dpu_color *color;

	struct dpu_idle_ctx *idle_ctx;

	struct dpu_core_perf *core_perf;

	struct dpu_tui *tui;

	struct dpu_ddr_dvfsok_info *ddr_dvfsok_info;

	bool crc_dump_enable;

	bool dpu_in_exceptional_state;
	bool auto_recovery_en;

	bool flush_bg_at_recovery;

	struct dpu_dbg_ctx *dbg_ctx;

	struct drm_atomic_state *suspend_state;

	struct dpu_kms_platform_ops *platform_ops;

	int reset_ctrl_display_id;
};

static inline struct drm_connector *__find_connector(struct drm_device *dev,
		u32 *iter_mask)
{
	struct drm_connector *found = NULL;
	struct drm_connector *connector;
	struct drm_mode_config *config;
	unsigned long flags;

	if (!dev) {
		DPU_ERROR("invalid device pointer\n");
		return NULL;
	}

	config = &dev->mode_config;
	spin_lock_irqsave(&config->connector_list_lock, flags);
	list_for_each_entry(connector, &config->connector_list, head) {
		if (!((*iter_mask) & drm_connector_mask(connector)))
			continue;

		found = connector;
		*iter_mask &= ~drm_connector_mask(connector);
		break;
	}
	spin_unlock_irqrestore(&config->connector_list_lock, flags);

	return found;
}

/**
 * for_each_connector_per_crtc - iterate connector per one crtc
 * @connector: drm connector pointer for each connector instance
 * @crtc_state: drm crtc state pointer
 * @iter_mask: temporary u32 mask for iteration
 */
#define for_each_connector_per_crtc(connector, crtc_state, iter_mask) \
	for (iter_mask = crtc_state->connector_mask, \
		connector = __find_connector(crtc_state->crtc->dev, &iter_mask); \
		connector; connector = __find_connector( \
		crtc_state->crtc->dev, &iter_mask))

/**
 * for_each_connector_per_old_new_crtc - iterate connector per one crtc
 * @connector: drm connector pointer for each connector instance
 * @old_state: old drm crtc state pointer
 * @new_state: new drm crtc state pointer
 * @iter_mask: temporary u32 mask for iteration
 */
#define for_each_connector_per_old_new_crtc(connector, old_state, new_state, iter_mask) \
	for (iter_mask = old_state->connector_mask | new_state->connector_mask, \
		connector = __find_connector(new_state->crtc->dev, &iter_mask); \
		connector; connector = __find_connector( \
		new_state->crtc->dev, &iter_mask))

/**
 * is_clone_mode - check crtc mode
 * @state: the pointer of drm_atomic_state
 * @connector_state: the pointer of drm_connector_state
 *
 * Return: true for clone mode, otherwise false
 */
bool is_clone_mode(struct drm_atomic_state *state,
		struct drm_connector_state *connector_state);

/**
 * get_cloned_connector_type - get the type of the cloned connector
 * @state: the pointer of drm_atomic_state
 * @connector_state: the pointer of drm_connector_state
 * @id: the returned connector id
 *
 * Return: the enum value of connector type or -errno on failure case
 */
int get_cloned_connector_type(struct drm_atomic_state *state,
		struct drm_connector_state *connector_state, int *id);

/**
 * The pre_commit/post_commit callback register/unregister APIs
 * @drm_dev: the pointer of drm device
 * @commit: the callback function pointer
 * @data: the data pointer for callback
 *
 * Return: zero on success, -ERRNO on failure
 *
 * Note: The commit callback should be registered in initialized stage
 */
int dpu_kms_pre_commit_cb_register(struct drm_device *drm_dev,
		void (*commit)(struct drm_atomic_state *, void *), void *data);
void dpu_kms_pre_commit_cb_unregister(struct drm_device *drm_dev,
		void (*commit)(struct drm_atomic_state *, void *));
int dpu_kms_post_commit_cb_register(struct drm_device *drm_dev,
		void (*commit)(struct drm_atomic_state *, void *), void *data);
void dpu_kms_post_commit_cb_unregister(struct drm_device *drm_dev,
		void (*commit)(struct drm_atomic_state *, void *));

/**
 * dpu_kms_obj_init - initialize dpu kms object
 * @drm_dev: the pointer of drm device
 *
 * Return: zero on success, -ERRNO on failure
 */
int dpu_kms_obj_init(struct drm_device *drm_dev);

/**
 * dpu_kms_res_init - de-initialize dpu kms object
 * @drm_dev: the pointer of drm device
 */
void dpu_kms_obj_deinit(struct drm_device *drm_dev);

static inline bool need_enable_crtc(struct drm_crtc_state *new_state)
{
	return new_state->active && new_state->active_changed;
}

static inline bool need_disable_crtc(struct drm_crtc_state *new_state)
{
	return !new_state->active && new_state->active_changed;
}

void dpu_force_refresh_event_notify(struct drm_connector *connector);

void dpu_kms_fence_force_signal(struct drm_crtc *crtc, bool need_dump);

void dpu_virt_pipe_state_swap(struct dpu_virt_pipeline *pipeline);

void dpu_virt_pipe_partial_cfg_update(struct dpu_virt_pipeline *pipeline,
		u32 old_height,
		u32 new_height);

void dpu_kms_exception_recovery(struct dpu_virt_pipeline *pipeline,
		struct drm_atomic_state *old_state,
		struct drm_crtc_state *new_crtc_state,
		struct drm_crtc *crtc);

void dpu_kms_pipe_commit(struct list_head *cb_list,
		struct drm_atomic_state *state,
		struct drm_crtc_state *new_state);

int dpu_kms_register_module(struct dpu_kms *dpu_kms,
		struct dpu_kms_module *module);

void dpu_kms_unregister_modules(struct dpu_kms *dpu_kms);

void dpu_kms_register_platform_ops(struct dpu_kms *dpu_kms);

struct dpu_kms *to_dpu_kms(struct drm_device *drm_dev);

static inline u32 _get_rch_mask(struct dpu_kms_module_param *param,
		struct dpu_kms *dpu_kms, bool new_state)
{
	struct drm_crtc_state *state;
	struct dpu_plane *dpu_plane;
	struct drm_plane *plane;
	u32 rch_mask = 0;

	if (new_state)
		state = param->new_state;
	else
		state = param->old_state;

	drm_for_each_plane_mask(plane, dpu_kms->drm_dev, state->plane_mask) {
		dpu_plane = to_dpu_plane(plane);

		if (dpu_plane->hw_rch)
			rch_mask |= BIT(dpu_plane->hw_rch->hw.blk_id);
	}

	return rch_mask;
}

#endif /* _DPU_KMS_H_ */
