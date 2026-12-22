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

#ifndef _DPU_CRTC_H_
#define _DPU_CRTC_H_

#include <drm/drm_crtc.h>
#include <linux/hrtimer.h>
#include <linux/workqueue.h>
#include <linux/atomic.h>
#include <display/xring_dpu_drm.h>
#include "display/xring_stripe_common.h"
#include "dpu_cap.h"
#include "dpu_hw_mixer.h"
#include "dpu_hw_dsc.h"
#include "dpu_post_color.h"
#include "dpu_core_perf.h"
#include "dpu_hw_outctrl_pre_cmps.h"
#include "dpu_dscw.h"

#define ARGB_COMPONENT_B_SHIFT 0
#define ARGB_COMPONENT_B_LENGTH 10
#define ARGB_COMPONENT_G_SHIFT 10
#define ARGB_COMPONENT_G_LENGTH 10
#define ARGB_COMPONENT_R_SHIFT 20
#define ARGB_COMPONENT_R_LENGTH 10
#define ARGB_COMPONENT_A_SHIFT 30
#define ARGB_COMPONENT_A_LENGTH 8

#define ARGB_TO_COMPONENT_X(argb, offset, len) \
		(((argb) & (BITS_MASK(offset, len))) >> (offset))

/**
 *  @argb: A[30:37], R[20:29], G[10:19], B[0:9]
 */
#define ARGB_TO_COMPONENT_B(argb) ARGB_TO_COMPONENT_X(argb, \
		ARGB_COMPONENT_B_SHIFT, ARGB_COMPONENT_B_LENGTH)
#define ARGB_TO_COMPONENT_G(argb) ARGB_TO_COMPONENT_X(argb, \
		ARGB_COMPONENT_G_SHIFT, ARGB_COMPONENT_G_LENGTH)
#define ARGB_TO_COMPONENT_R(argb) ARGB_TO_COMPONENT_X(argb, \
		ARGB_COMPONENT_R_SHIFT, ARGB_COMPONENT_R_LENGTH)
#define ARGB_TO_COMPONENT_A(argb) ARGB_TO_COMPONENT_X(argb, \
		ARGB_COMPONENT_A_SHIFT, ARGB_COMPONENT_A_LENGTH)

/* HWC zorder 0 is the bottom layer, KMS zorder 0 is the top layer */
#define TO_HW_ZORDER(zpos) (MAX_PLANE_ZPOS - (zpos))

/* Check if the layer exceeds the boundary */
#define CHECK_LAYER_BOUNDS(offset, size, max_size) \
		(((size) > (max_size)) || ((offset) > ((max_size) - (size))))

/**
 * dpu_crtc_for_each_solid_layer - Traverse all solid layers
 * @solid_layer: struct dpu_solid_layer
 * @i: u8 type constant
 */
#define dpu_crtc_for_each_solid_layer(solid_layer, i) \
		for (i = 0; i < (solid_layer).count; i++)

#define dpu_crtc_for_each_side_solid_layer(solid_layer, i, side) \
	for ((i) = 0; (i) < (solid_layer).count; (i)++) \
		for_each_if(((solid_layer).cfg[(i)].layer_side == (side)) || \
			((solid_layer).cfg[(i)].layer_side == BOTH_SIDE))

enum dpu_crtc_type {
	DPU_CRTC_NONE = 0,
	DPU_CRTC_PRIMARY,
	DPU_CRTC_SECONDARY,
	DPU_CRTC_THIRD,
	DPU_CRTC_FOURTH,
	DPU_CRTC_FIFTH,
	DPU_CRTC_SIXTH,
};

/**
 * dpu_crtc_event_work - interrupt event work data structure
 * @work: for interrupt work thread
 * @event_type: crtc event type
 * @dpu_crtc: point to dpu crtc
 * @cb: call back func pointer
 */
struct dpu_crtc_event_work {
	struct work_struct work;
	u32 event_type;
	void *dpu_crtc;
	void (*cb)(struct drm_crtc *crtc);
};

#define DPU_EVENT_IRQ_NAME_LEN	60

/**
 * dpu_crtc_event - dpu crtc events
 * @event_irq_name: event's irq name
 * @event_type: crtc event type
 * @irq_handle: interrupt handle (registered once, enable/disable at runtime)
 * @active: whether this event is currently enabled by user
 * @pending_enable: enable requested but hw_mixer not ready, pending for screen-on
 * @enable: event enable func pointer
 * @cb: event call back func pointer
 * @head: head in crtc event list
 */
struct dpu_crtc_event {
	char event_irq_name[DPU_EVENT_IRQ_NAME_LEN];
	u32 event_type;
	struct dpu_irq_handle *irq_handle;
	bool active;
	bool pending_enable;
	int (*enable)(struct drm_crtc *crtc, bool enable, void *event);
	int (*cb)(struct drm_crtc *crtc);
	struct list_head head;
};

/**
 * dpu_crtc_platform_ops - the dpu crtc platform ops
 * @post_pipe_config: config each platform's post pipe hw block
 * @post_pipe_status_dump: dump each platform's post pipe hw block
 */
struct dpu_crtc_platform_ops {
	void (*post_pipe_config)(struct drm_crtc *crtc, struct post_pipe_cfg *cfg);
	void (*post_pipe_status_dump)(struct drm_crtc *crtc);
};

/**
 * dpu_crtc - the dpu crtc struture
 * @base: the drm crtc
 * @hw_mixer: the hardware handle of mixer
 * @hw_post_pipe_top: the hardware handle of post_pipe_top
 * @hw_dsc: the hardware handle of dsc
 * @dsc_cfg: dsc config parameters from panel
 * @type: current type of this crtc
 * @solid_layer_prop: the pointer of solid layer property
 * @present_fence_ptr_prop: the pointer of present fence fd property
 * @release_fence_ptr_prop: the pointer of release fence fd property
 * @frame_number_prop: the pointer of frame number property
 * @dscw_blob_prop: the pointer of dscw blob property
 * @dscw_blob_size: the size of dscw blob
 * @dscr_blob_prop: the pointer of dscr blob property
 * @dscr_blob_size: the size of dscr blob
 * @cmdlist_node_prop: cmdlist node propperty pointer for user cmdlist
 * @ext_state_prop: packed crtc scalar props (see dpu_crtc_ext_state)
 * @wb_info_prop: the pointer of wb info property
 * @comp_slice_prop: the pointer of composer slice property
 * @async_off_prop: the pointer of async power off
 * @postpq: the pointer to color postpq
 * @event_list: user event list
 * @event_lock: lock for user event list
 * @event_wq: workqueue for crtc events
 * @print_commit_info_cnt: used to count the number of printing commit info
 * @underflow_frame_no: the frame no has underflow
 * @platform_ops: the crtc platform ops
 * @pre_crtc_type: init crtc type with first frame
 */
struct dpu_crtc {
	struct drm_crtc base;

	struct dpu_hw_mixer *hw_mixer;
	struct dpu_hw_mixer *hw_mixer_bind;
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;
	struct dpu_hw_post_pipe_top *hw_post_pipe_top_bind;
	struct dpu_hw_outctrl_pre_cmps *hw_outctrl_pre_cmps;
	struct dpu_hw_dsc_rdma_top *hw_dsc_rdma_top;
	struct dpu_hw_dsc_rdma *hw_dsc_rdma;
	struct dpu_hw_dsc_rdma *hw_dsc_rdma_demura;
	struct dpu_hw_dsc_wdma *hw_dsc_wdma;
	struct dpu_hw_dsc *hw_dsc;
	struct dpu_hw_dsc *hw_dsc_bind;
	struct dpu_dsc_config dsc_cfg;
	enum dpu_crtc_type type;

	struct drm_property *solid_layer_prop;
	struct drm_property *present_fence_ptr_prop;
	struct drm_property *release_fence_ptr_prop;
	struct drm_property *frame_number_prop;
	struct drm_property *dscw_blob_prop;
	u32 dscw_blob_size;
	struct drm_property *dscr_blob_prop;
	u32 dscr_blob_size;

	struct drm_property *cmdlist_node_prop;
	struct drm_property *wb_info_prop;
	struct drm_property *comp_slice_prop;
	struct drm_property *async_off_prop;
	struct drm_property *bl_prop;

	/* packed crtc scalar props, see dpu_crtc_ext_state */
	struct drm_property *ext_state_prop;

	struct color_postpq *postpq;
	bool need_postpq_restore;

	struct list_head event_list;
	spinlock_t event_lock;
	struct workqueue_struct *event_wq;
	u32 print_commit_info_cnt;
	atomic64_t vsync_timestamp;

	u64 underflow_frame_no;
	bool source_split_en;

	enum dpu_crtc_type pre_crtc_type;

	struct dpu_crtc_platform_ops *platform_ops;
};

#define to_dpu_crtc(x) container_of(x, struct dpu_crtc, base)

/**
 * dpu_crtc_state - the dpu crtc state structure
 * @base: the drm crtc state
 * @postpq_state: the post pq state data structure
 * @solid_layer: the solid layer data
 * @pu_cfg: the partial update config data
 * @bg_color: the background color value, A[37:30], R[29:20], G[19:10], B[9:0]
 * @lm_width: the layer mixer output width
 * @lm_height: the layer mixer output height
 * @frame_no: frame number from hw composer
 * @type: the current crtc type
 * @present_fence_ptr: the fd addr for present fence
 * @release_fence_ptr: the fd addr for release fence
 * @async_off_enable: the enable of async power off
 * @perf_params: the crtc's perf params
 * @node_id: cmdlist node id for crtc
 * @is_usr_node: non zero means has configed by hal
 * @mixer_need_update: mixer need update
 * @keep_power_on: ctrl frame power feature
 * @dscw_blob_ptr: the pointer of dscw blob
 * @dscr_blob_ptr: the pointer of dscr blob
 * @comp_slice: composer slice info for wb stripe
 * @wb_info: writeback info
 * @wb_rv_info: writeback reserve info
 */
struct dpu_crtc_state {
	struct drm_crtc_state base;

	struct color_postpq_state postpq_state;

	struct dpu_solid_layer solid_layer;
	u64 bg_color;
	u16 lm_height;
	u16 lm_width;
	struct dpu_pu_cfg pu_cfg;

	u64 frame_no;
	enum dpu_crtc_type type;
	u64 present_fence_ptr;
	u64 release_fence_ptr;
	bool async_off_enable;

	s64 node_id;
	u8 is_usr_node;

	u32 mixer_need_update;
	u32 keep_power_on;
	u32 rch_mask;

	u64 expected_present_time;

	struct composer_slice_node_info comp_slice;
	struct dpu_writeback_info wb_info;
	struct dpu_writeback_reserve_info wb_rv_info;

	struct drm_property_blob *dscw_blob_ptr;
	struct drm_property_blob *dscr_blob_ptr;
	struct dpu_dscwr_buf_addr_info dscw_buf_addr_info;
	struct dpu_dscwr_buf_addr_info dscr_buf_addr_info[DPU_DSCR_HW_TYPE_MAX];

	u32 bl_level;
	bool bl_changed;
};

#define to_dpu_crtc_state(x) container_of(x, struct dpu_crtc_state, base)

/**
 * dpu_crtc_event_register - register crtc events
 * @crtc: the pointer of drm crtc
 * @func: call back func for intr thread
 * Return: 0 on success, error number on failure
 */
void dpu_crtc_intr_event_queue(struct drm_crtc *crtc,
		void (*func)(struct drm_crtc *crtc));

/**
 * dpu_crtc_event_register - register crtc events
 * @crtc: the pointer of drm crtc
 * @event_type: event in enum dpu_drm_event_type
 * @enable: true for enable event, or false fo disable event
 * Return: 0 on success, error number on failure
 */
int dpu_crtc_event_enable(struct drm_crtc *crtc,
		u32 event_type, bool enable);

/**
 * dpu_crtc_init - init dpu crtc
 * @drm_dev: the pointer of drm device
 * @primary: the pointer of primary plane for crtc
 *
 * Return: valid pointer on success, error pointer on failure
 */
struct drm_crtc *dpu_crtc_init(struct drm_device *drm_dev,
		struct drm_plane *primary);


void dpu_crtc_outctrl_cfg(struct drm_crtc *crtc, struct post_pipe_cfg *cfg);

/**
 * dpu_crtc_tpg_fill_color - fill pure color for crtc
 * @crtc: pointer of drm_crtc
 * @color: color for fill
 * @enable: fill or clear the color
 */
void dpu_crtc_tpg_fill_color(struct drm_crtc *crtc, u32 color, bool enable);

/**
 * is_dsi_display - check whether current crtc is dsi display or not
 * @new_state: the pointer for drm_crtc_state
 *
 * Return true for dsi display, false for other display
 */
bool is_dsi_display(struct drm_crtc_state *new_state);

/**
 * is_dsi_display_for_type - check whether current crtc is a specific DSI display
 * @new_state: the pointer for drm_crtc_state
 * @type: expected dsi display type (enum dsi_display_type)
 *
 * Return true when the active display is DSI and matches @type, false otherwise.
 */
bool is_dsi_display_for_type(struct drm_crtc_state *new_state, uint32_t type);


/**
 * is_primary_display - check whether current crtc is primary display or not
 * @new_state: the pointer for drm_crtc_state
 *
 * Return true for primary display, false for other display
 */
bool is_primary_display(struct drm_crtc_state *new_state);

/**
 * is_pu_area_changed - check whether current partial update area changed
 * @new_state: the pointer for drm_crtc_state
 * @state: the pointer for drm_atomic_state
 *
 * Return true for changed, false for not changed
 */
bool is_pu_area_changed(struct drm_crtc_state *new_state, struct drm_atomic_state *state);

/**
 * need_mode_switch - check whether current crtc is need switch mode
 * @new_state: the pointer for drm_crtc_state
 *
 */
static inline bool need_mode_switch(struct drm_crtc_state *new_state)
{
	return new_state->active && new_state->mode_changed;
}

/**
 * get_crtc_size - get mixer output size
 * @dpu_cstate: the dpu crtc state structure
 * @crtc_width: mixer output width
 * @crtc_height: mixer output height
 */
void get_crtc_size(struct dpu_crtc_state *dpu_cstate, u32 *crtc_width,
		u32 *crtc_height);

/**
 * dpu_crtc_dsc_cfg_update - update dsc cfg
 * @param param Pointer to DPU KMS module parameters
 */
void dpu_crtc_dsc_cfg_update(struct dpu_kms_module_param *param);

/**
 * dpu_crtc_hw_state_init - init hw state of crtc
 *
 * @crtc: dpu_crtc_hw_state_init
 */
void dpu_crtc_hw_state_init(struct drm_crtc *crtc);

u64 get_calibrated_vsync_timestamp(struct drm_crtc *crtc);


/**
 * dpu_crtc_event_irq_toggle - enable/disable event interrupt handler
 * @crtc: the drm crtc
 * @event: the dpu crtc event
 * @enable: true to enable, false to disable
 *
 * On enable: gets intr_type from crtc. If hw_mixer not ready, marks pending.
 * On disable: zero dependency, uses framework's recorded active state.
 *
 * Return: 0 on success, error number on failure
 */
int dpu_crtc_event_irq_toggle(struct drm_crtc *crtc,
		struct dpu_crtc_event *event, bool enable);

/**
 * dpu_crtc_flush_pending_event_irqs - process pending event enables
 * @crtc: the drm crtc
 * @intr_type: the interrupt pipe type (known at screen-on time)
 *
 * Called during screen-on (update_irq_state) to enable events that were
 * requested before hw_mixer was available.
 */
void dpu_crtc_flush_pending_event_irqs(struct drm_crtc *crtc,
		enum dpu_intr_type intr_type);

/**
 * dpu_crtc_register_platform_ops - reigster crtc platform ops
 * @crtc: the drm crtc
 */
int dpu_crtc_register_platform_ops(struct drm_crtc *crtc);

static inline u32 dpu_get_pipe_width(const struct dpu_crtc *dpu_crtc,
		const struct dpu_crtc_state *cstate)
{
	u32 w = cstate->lm_width && cstate->lm_height ?
			cstate->lm_width : cstate->base.mode.hdisplay;

	return dpu_crtc->source_split_en ? (w / 2) : w;
}

/**
 * trigger dsc ack during recovery by write some registers
 * @crtc: the drm crtc
 */
void dpu_crtc_dsc_ack_trigger(struct drm_crtc *crtc);

#endif /* _DPU_CRTC_H_ */
