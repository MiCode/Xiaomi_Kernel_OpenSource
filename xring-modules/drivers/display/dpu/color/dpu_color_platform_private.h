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

#ifndef _DPU_COLOR_PLATFORM_PRIVATE_H_
#define _DPU_COLOR_PLATFORM_PRIVATE_H_

#include <drm/drm_crtc.h>
#include <drm/drm_plane.h>

struct dpu_color;
struct color_postpq;
struct plane_color;
struct dpu_res_mgr_ctx;
struct dpu_pre_color_hw_blks;

/* callback functions for registering the postPQ module to CRTC */
struct color_postpq_funcs {
	/**
	 * create_properties - create properties for all of the post PQ modules
	 * @crtc: pointer to drm_crtc
	 *
	 * Return: zero on success, -ERRNO on failure
	 */
	int (*create_properties)(struct drm_crtc *crtc);

	/**
	 * set_property - set a post pq property
	 * @crtc: pointer to drm_crtc
	 * @state: pointer to drm_crtc
	 * @property: property that needs to be set
	 * @val: value of property
	 * Return: zero on success, -ERRNO on failure
	 */
	int (*set_property)(struct drm_crtc *crtc,
			struct drm_crtc_state *state,
			struct drm_property *property, uint64_t val);

	/**
	 * get_property - get a property of postPQ
	 * @crtc: pointer to drm_crtc
	 * @property: property that configured before
	 * @val: value of property
	 * Return: zero on success, -ERRNO on failure
	 */
	int (*get_property)(struct drm_crtc *crtc,
			struct drm_property *property, uint64_t *val);

	/**
	 * check_properties - verify the properties for postPQ
	 * @crtc: pointer to drm_crtc
	 *
	 * Return: zero on success, -ERRNO on failure
	 */
	int (*check_properties)(struct drm_crtc *crtc,
			struct drm_crtc_state *state);

	/**
	 * destroy_state - clear state pq info in the state
	 * @crtc: pointer to drm_crtc
	 * @state: pointer to drm_crtc_state
	 * Return: zero on success, -ERRNO on failure
	 */
	int (*destroy_state)(struct drm_crtc *crtc,
			struct drm_crtc_state *state);

	/**
	 * commit - commit properties to HW modules
	 * @crtc: pointer to drm_crtc
	 * Return: zero on success, -ERRNO on failure
	 */
	int (*commit)(struct drm_crtc *crtc);

	/**
	 * pipe_init - init post pq pipe
	 * @crtc: pointer to drm_crtc
	 * Return: zero on success, -ERRNO on failure
	 */
	int (*pipe_init)(struct drm_crtc *crtc);

	/**
	 * hw_restore - restore post pq pipe cfg
	 * @crtc: pointer to drm_crtc
	 * Return: zero on success, -ERRNO on failure
	 */
	int (*hw_restore)(struct drm_crtc *crtc);

	/**
	 * status_dump - postpq hw module status dump
	 * @crtc: pointer to drm_crtc
	 */
	void (*status_dump)(struct drm_crtc *crtc);

	/**
	 * event_init - postpq event init
	 * @crtc: pointer to drm_crtc
	 * @event: pointer to dpu crtc event
	 */
	int (*event_init)(struct drm_crtc *crtc, void *event);

	/**
	 * clear - postpq property value clear
	 * @crtc: pointer to drm_crtc
	 * @state: pointer to drm_crtc_state
	 */
	int (*clear)(struct drm_crtc *crtc, struct drm_crtc_state *state);
};

struct pingpong_tag {
	bool pong;
	bool switched;
	bool use_cpu;
};

/* callback functions for registering the pre PQ modules to plane */
struct plane_color_funcs {
	/**
	 * create_properties - create properties for all of the post PQ modules
	 * @plane: pointer to drm_plane
	 *
	 * Return: zero on success, -ERRNO on failure
	 */
	int (*create_properties)(struct drm_plane *plane);

	/**
	 * set_property - set a post pq property
	 * @plane: pointer to drm_plane
	 * @state: pointer to drm_plane_state
	 * @property: property that needs to be set
	 * @val: value of property
	 * Return: zero on success, -ERRNO on failure
	 */
	int (*set_property)(struct drm_plane *plane,
			struct drm_plane_state *state,
			struct drm_property *property, uint64_t val);

	/**
	 * set_property - set a post pq property
	 * @plane: pointer to drm_plane
	 * @state: pointer to drm_plane_state
	 * @property: property that needs to be set
	 * @val: value of property
	 * Return: zero on success, -ERRNO on failure
	 */
	int (*get_property)(struct drm_plane *plane,
		const struct drm_plane_state *state,
		struct drm_property *property, u64 *val);

	/**
	 * check_properties - verify the properties for prepq
	 * @plane: pointer to drm_plane
	 * Return: zero on success, -ERRNO on failure
	 */
	int (*check_properties)(struct drm_plane *plane,
			struct drm_plane_state *state);

	/**
	 * duplicate_state - dpulicate the properties for prepq
	 * @new_state: pointer to new drm_plane_state
	 * @old_state: pointer to old drm_plane_state
	 * Return: zero on success, -ERRNO on failure
	 */
	int (*duplicate_state)(struct drm_plane_state *new_state,
			struct drm_plane_state *old_state);

	/**
	 * destroy_state - dpulicate the properties for prepq
	 * @plane: pointer to drm_plane
	 * @state: ointer to drm_plane_state
	 * Return: zero on success, -ERRNO on failure
	 */
	void (*destroy_state)(struct drm_plane *plane,
			struct drm_plane_state *state);

	/**
	 * commit - commit properties to HW modules
	 * @plane: pointer to drm_plane
	 * Return: zero on success, -ERRNO on failure
	 */
	int (*commit)(struct drm_plane *plane);
};

/**
 * color_base_event - the common event data structure
 * @enable: enable or disable inspect statistics
 * @blob: inspect data blob
 */
struct color_base_event {
	bool enable;
	struct drm_property_blob *blob;
};

/**
 * color_hist_event - the histogram event data structure
 * @enable: enable or disable hist statistics
 * @hist_read_mode: 0 for reading hist data on each eof, 1 for reading once
 * @read_cnt: used in read mode 1
 * @hist_blob: hist data blob
 */
struct color_hist_event {
	bool enable;
	u32 hist_read_mode;
	atomic_t read_cnt;
	struct drm_property_blob *hist_blob;
};

/* post pq common define */
typedef void (*postpq_prop_create_func_t)(struct drm_crtc *crtc,
		struct color_postpq *postpq);
void postpq_prop_create_funcs_init(postpq_prop_create_func_t *func);

typedef void (*postpq_feature_commit_func_t)(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg);
void postpq_feature_commit_funcs_init(postpq_feature_commit_func_t *func);

typedef void (*postpq_module_flush_func_t)(struct color_postpq *postpq);
void postpq_module_flush_funcs_init(postpq_module_flush_func_t *func);

typedef void (*postpq_module_init_func_t)(struct color_postpq *postpq,
		struct postpq_hw_init_cfg *cfg);
void postpq_module_init_funcs_init(postpq_module_init_func_t *func);

/**
 * dpu_color_postpq_blob_init - create the post-color instance for each crtc
 */
void dpu_color_postpq_blob_init(struct drm_crtc *crtc, struct color_postpq *postpq);

int dpu_color_postpq_event_init(struct drm_crtc *crtc, void *event);

int to_postpq_module_idx(u32 feature);

void postpq_feature_enable(struct drm_crtc *crtc, struct color_postpq *postpq);

/* pre pq common define*/
int dpu_pre_color_create_properties(struct drm_plane *plane);

int dpu_pre_color_commit(struct drm_plane *plane);

int dpu_color_prepq_event_init(struct drm_crtc *crtc, void *event);

int dpu_prepq_blob_init(struct dpu_color **color, struct drm_device *dev);

void dpu_prepq_blob_deinit(struct dpu_color *color);

void *to_dpu_hw_post_feature(u32 feature, struct color_postpq *postpq);

void *to_dpu_post_pq_event(u32 feature, struct color_postpq *postpq);

void dpu_color_postpq_status_dump(struct drm_crtc *crtc);

void dpu_pre_color_set_cmd_node_platform(struct plane_color *color, s64 *cmd_node);

void dpu_color_prepq_status_dump(struct dpu_pre_color_hw_blks *color_hw_blks);

int dpu_pre_color_hw_blk_release_platform(struct dpu_res_mgr_ctx *ctx,
		struct plane_color *color);

int dpu_pre_color_hw_blk_reserve_platform(struct dpu_res_mgr_ctx *ctx,
		struct plane_color *color, u8 extender_mode, u32 pipe, u32 rch_id);

void dpu_pre_color_hw_blk_update_platform(struct plane_color *color,
		struct dpu_pre_color_hw_blks *color_hw_blks);

bool dpu_color_postpq_need_restore_partition(struct drm_crtc *crtc);

bool dpu_color_postpq_need_skip_commit_feature(struct drm_crtc *crtc, uint32_t feature);

bool dpu_color_postpq_need_skip_flush_feature(struct drm_crtc *crtc, int module_idx);

void dpu_color_postpq_hw_cfg_size_set(struct drm_crtc_state *state);

#endif /* _DPU_COLOR_PLATFORM_PRIVATE_H_ */
