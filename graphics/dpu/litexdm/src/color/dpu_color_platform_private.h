/* SPDX-License-Identifier: GPL-2.0 */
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

#ifndef _DPU_COLOR_PLATFORM_PRIVATE_H_
#define _DPU_COLOR_PLATFORM_PRIVATE_H_

#include "litexdm.h"

struct color_postpq;
struct plane_color;
struct composer;

/* callback functions for registering the postPQ module to CRTC */
struct color_postpq_funcs {
	/**
	 * commit - commit properties to HW modules
	 * @crtc: pointer to drm_crtc
	 * Return: zero on success, -ERRNO on failure
	 */
	int (*commit)(struct composer *comp);

	/**
	 * pipe_init - init post pq pipe
	 * @crtc: pointer to drm_crtc
	 * Return: zero on success, -ERRNO on failure
	 */
	int (*pipe_init)(struct composer *comp);
};

struct pingpong_tag {
	bool pong;
	bool switched;
};

/* callback functions for registering the pre PQ modules to plane */
struct plane_color_funcs {
	/**
	 * commit - commit properties to HW modules
	 * @layer_info: pointer to layer
	 * Return: zero on success, -ERRNO on failure
	 */
	int (*commit)(disp_layer_t *layer_info);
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
	uint32_t hist_read_mode;
	uint32_t read_cnt;
};

/* post pq common define */
typedef void (*postpq_feature_commit_func_t)(struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg);
void postpq_feature_commit_funcs_init(postpq_feature_commit_func_t *func);

typedef void (*postpq_module_flush_func_t)(struct color_postpq *postpq);
void postpq_module_flush_funcs_init(postpq_module_flush_func_t *func);

typedef void (*postpq_module_init_func_t)(struct color_postpq *postpq,
		struct postpq_hw_init_cfg *cfg);
void postpq_module_init_funcs_init(postpq_module_init_func_t *func);


void postpq_feature_enable(struct composer *comp, struct color_postpq *postpq);

void *to_dpu_hw_post_feature(uint32_t feature, struct color_postpq *postpq);

#endif /* _DPU_COLOR_PLATFORM_PRIVATE_H_ */
