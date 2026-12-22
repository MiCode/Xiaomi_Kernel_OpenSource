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

#include "dpu_cap.h"
#include "dpu_crtc.h"

struct dpu_kms;

/**
 * dpu_connector_info - the dpu connector resource info structure
 * @name: the connector type id
 * @blk_id: the resource block index
 */
struct dpu_connector_info {
	int type;
	int blk_id;
};

/**
 * dpu_res_reservation_table - dpu resource reservation table structure
 * @type: the crtc type value
 * @connectors: the available connector info
 */
struct dpu_res_reservation_table {
	enum dpu_crtc_type crtc_type;
	struct dpu_connector_info connectors[MAX_CRTC_COUNT];
};

extern const struct dpu_res_reservation_table g_dpu_res_table[];
extern const unsigned int g_dpu_res_table_size;

/**
 * dpu_res_helper_resource_reserve - reserve dpu resources
 * @dpu_kms: the dpu kms pointer
 * @state: the atomic state pointer
 * @test_only: test only flag
 *
 * Return: zero on success, -error number on failure
 */
int dpu_res_helper_resource_reserve(struct dpu_kms *dpu_kms,
		struct drm_atomic_state *state, bool test_only);

/**
 * dpu_res_helper_resource_release - release dpu resources
 * @dpu_kms: the dpu kms pointer
 * @state: the atomic state pointer
 * @finish: finish flag
 */
void dpu_res_helper_resource_release(struct dpu_kms *dpu_kms,
		struct drm_atomic_state *state, bool finish);

void dpu_res_helper_platform_resource_reserve(struct dpu_res_mgr_ctx *res_mgr_ctx,
		struct dpu_crtc *dpu_crtc, u32 index, int blk_id);

void dpu_res_helper_platform_resource_release(struct dpu_res_mgr_ctx *ctx,
		struct dpu_crtc *dpu_crtc);
