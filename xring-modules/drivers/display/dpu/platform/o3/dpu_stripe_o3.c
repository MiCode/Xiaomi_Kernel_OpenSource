// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2023-2024 XiaoMi, Inc.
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
#include <drm/drm_atomic_helper.h>
#include <drm/drm_plane.h>
#include <drm/drm_crtc_helper.h>
#include <drm/drm_atomic.h>
#include "dpu_cmdlist_node.h"
#include "dpu_cmdlist_frame_mgr.h"
#include "dpu_hw_rch.h"
#include "dpu_format.h"
#include "../../dpu_wb/dpu_stripe.h"
#include "dpu_hw_stripe.h"

#define HW_STRIPE_MIXER_REG_NUM        8
#define LAYER_STRIPE_REG_NUM           38
#define WB_STRIPE_REG_NUM              100
#define SCALER_PHASE_LOW_32_BIT        0x00000000ffffffff
#define SCALER_PHASE_HIGH_1_BIT        0x0000000100000000
#define RCH3 3
static bool g_stripe_enable;

static void dpu_hw_plane_stripe_calculate_valid_stripe(struct drm_plane *plane)
{
	struct display_rch_stripe_info plane_stripe_cfg;
	struct dpu_plane_state *dpu_plane_state;
	struct drm_property_blob *blob = NULL;
	u16 valid_stripe_count = 0;
	int i;

	if (!plane) {
		DPU_ERROR("NULL plane pointer Error\n");
		return;
	}

	dpu_plane_state = to_dpu_plane_state(plane->state);

	if (!dpu_plane_state) {
		DPU_ERROR("NULL dpu_plane_state pointer Error\n");
		return;
	}

	if (dpu_plane_state->plane_stripe_count <= MIN_STRIPE_COUNT) {
		dpu_plane_state->plane_valid_stripe_count = valid_stripe_count;
		return;
	}
	g_stripe_enable = true;
	blob = drm_property_lookup_blob(plane->dev, dpu_plane_state->stripe_para_blob_id);
	if (!blob) {
		DPU_ERROR("lookup stripe blob failed, id=%llu\n",
				dpu_plane_state->stripe_para_blob_id);
		return;
	}
	STRIPE_DEBUG("plane stripe blob_para == %p", blob);

	/* set cfg to cmdlist regs */
	for (i = 0; i < dpu_plane_state->plane_stripe_count; i++) {
		memcpy(&plane_stripe_cfg,
			(struct display_rch_stripe_info *)(blob->data) + i,
			sizeof(struct display_rch_stripe_info));

		if (plane_stripe_cfg.layer_crop_rect.w != 0)
			valid_stripe_count++;
	}
	STRIPE_DEBUG("cyrrect plane has %d valid stripe", valid_stripe_count);
	dpu_plane_state->plane_valid_stripe_count = valid_stripe_count;

	drm_property_blob_put(blob);
}

void dpu_hw_plane_stripe_cmdlist_prepare(struct drm_plane *plane)
{
	struct dpu_plane *dpu_plane;
	struct dpu_plane_state *dpu_plane_state;
	int i;

	if (!plane) {
		DPU_ERROR("NULL plane pointer Error\n");
		return;
	}
	dpu_plane_state = to_dpu_plane_state(plane->state);

	if (!dpu_plane_state) {
		DPU_ERROR("NULL dpu_plane_state pointer Error\n");
		return;
	}
	dpu_hw_plane_stripe_calculate_valid_stripe(plane);
	for (i = 0; i < dpu_plane_state->plane_valid_stripe_count; i++) {
		dpu_plane = to_dpu_plane(plane);

		dpu_plane->plane_slice_node_id[i] = cmdlist_node_create(dpu_plane->hw_rch->hw.blk_id,
				NORMAL_TYPE, RDMA_RELOAD | PREPQ_RELOAD, CMDLIST_TOP_DPU);
		DPU_CMDLIST_INFO("dpu_plane->plane_slice_node_id[%d] = %lld\n", i,
				dpu_plane->plane_slice_node_id[i]);
		DPU_CMDLIST_INFO("one block config end");
	}
}

bool dpu_stripe_plane_cmdlist_append(struct drm_plane *plane, s64 frame_id)
{
	struct dpu_plane_state *dpu_pstate;
	struct dpu_plane *dpu_plane;
	u32 rch_id;
	int i;

	if (!plane)
		return false;

	dpu_plane = to_dpu_plane(plane);
	dpu_pstate = to_dpu_plane_state(plane->state);
	if (!dpu_pstate) {
		DPU_ERROR("NULL pointer Error\n");
		return false;
	}

	if (dpu_pstate->plane_valid_stripe_count <= MIN_STRIPE_COUNT)
		return false;

	rch_id = dpu_plane->hw_rch->hw.blk_id;
	for (i = 0; i < dpu_pstate->plane_valid_stripe_count; i++) {
		cmdlist_cfg_rdy_set(dpu_plane->plane_slice_node_id[i],
				CMDLIST_RDMA_CFG_RDY(rch_id) |
				CMDLIST_PREPQ_CFG_RDY(rch_id));
		cmdlist_frame_node_append(frame_id, &dpu_plane->plane_slice_node_id[i],
			DELETE_WITH_FRAME);
	}

	return true;
}

static int dpu_plane_create_stripe_para_properties(struct drm_plane *plane,
		struct dpu_plane *dpu_plane)
{
	struct drm_property *property;

	if (!plane || !dpu_plane) {
		DPU_ERROR("NULL drm_plane pointer or NULL dpu_plane pointer\n");
		return -EFAULT;
	}

	property = drm_property_create(plane->dev, DRM_MODE_PROP_BLOB,
			"plane_stripe_para_prop", 0);
	if (!property) {
		DPU_ERROR("drm_property_create fail: plane_stripe_para_prop\n");
		return -ENOMEM;
	}
	drm_object_attach_property(&plane->base, property, 0);
	dpu_plane->stripe_para_blob_prop = property;
	dpu_plane->stripe_para_blob_size =
			sizeof(struct display_rch_stripe_info) * MAX_STRIPE_COUNT;

	return 0;
}

int dpu_plane_create_stripe_properties(struct drm_plane *plane)
{
	struct dpu_plane *dpu_plane;

	if (!plane) {
		DPU_ERROR("invalid parameters, %pK\n", plane);
		return -EINVAL;
	}
	dpu_plane = to_dpu_plane(plane);
	if (dpu_plane_create_stripe_para_properties(plane, dpu_plane) != 0) {
		DPU_ERROR("create stripe para property fail\n");
		return -EINVAL;
	}
	return 0;
}

static void dpu_rdma_stripe_scaler_config(struct dpu_stripe_param *scaler_cfg,
		struct display_rch_stripe_info *stripe_cfg)
{
	scaler_cfg->scaler2d_v1.in_height =
			stripe_cfg->layer_scaler_stripe.scaler_in_rect.h;
	scaler_cfg->scaler2d_v1.in_width =
			stripe_cfg->layer_scaler_stripe.scaler_in_rect.w;
	scaler_cfg->scaler2d_v1.out_height =
			stripe_cfg->layer_scaler_stripe.scaler_out_rect.h;
	scaler_cfg->scaler2d_v1.out_width =
			stripe_cfg->layer_scaler_stripe.scaler_out_rect.w;
	scaler_cfg->scaler2d_v1.step_phase_width =
			stripe_cfg->layer_scaler_stripe.scaler_hor_delta;
	scaler_cfg->scaler2d_v1.step_phase_height =
			stripe_cfg->layer_scaler_stripe.scaler_ver_delta;
	scaler_cfg->scaler2d_v1.stripe_init_phase =
			stripe_cfg->layer_scaler_stripe.scaler_hor_init_phase;
}

static void dpu_rdma_stripe_scaler1d_config(struct dpu_stripe_param *scaler_cfg,
		struct display_rch_stripe_info *stripe_cfg)
{
	scaler_cfg->scaler1d8x8.input_height =
			stripe_cfg->layer_scaler_stripe.scaler_in_rect.h;
	scaler_cfg->scaler1d8x8.input_width =
			stripe_cfg->layer_scaler_stripe.scaler_in_rect.w;
	scaler_cfg->scaler1d8x8.output_height =
			stripe_cfg->layer_scaler_stripe.scaler_out_rect.h;
	scaler_cfg->scaler1d8x8.output_width =
			stripe_cfg->layer_scaler_stripe.scaler_out_rect.w;
	scaler_cfg->scaler1d8x8.hor_delta_phase =
			stripe_cfg->layer_scaler_stripe.scaler_hor_delta;
	scaler_cfg->scaler1d8x8.ver_delta_phase =
			stripe_cfg->layer_scaler_stripe.scaler_ver_delta;
	scaler_cfg->scaler1d8x8.hor_init_phase_h1b =
			(stripe_cfg->layer_scaler_stripe.scaler_hor_init_phase &
			SCALER_PHASE_HIGH_1_BIT) >> 32;
	scaler_cfg->scaler1d8x8.hor_init_phase_l32b =
			stripe_cfg->layer_scaler_stripe.scaler_hor_init_phase &
			SCALER_PHASE_LOW_32_BIT;
	scaler_cfg->scaler1d8x8.ver_init_phase_h1b =
			(stripe_cfg->layer_scaler_stripe.scaler_ver_init_phase &
			SCALER_PHASE_HIGH_1_BIT) >> 32;
	scaler_cfg->scaler1d8x8.ver_init_phase_l32b =
			stripe_cfg->layer_scaler_stripe.scaler_ver_init_phase &
			SCALER_PHASE_LOW_32_BIT;
}

static void dpu_plane_set_stripe_config(struct dpu_hw_stripe *hw_stripe,
		struct dpu_hw_rch *hw_rch, struct drm_plane *plane,
		enum rdma_extender_mode mode)
{
	struct rdma_layer_stripe_cfg stripe_layer_cfg = {0};
	struct display_rch_stripe_info *plane_stripe_cfg = kzalloc(sizeof(*plane_stripe_cfg), GFP_KERNEL);
	struct dpu_stripe_param *stripe_pre_scaler_cfg = kzalloc(sizeof(*stripe_pre_scaler_cfg), GFP_KERNEL);
	struct dpu_plane_state *dpu_plane_state;
	struct dpu_plane *dpu_plane;
	struct drm_property_blob *blob = NULL;
	struct plane_color *color;
	bool is_scaler_2d = false;
	bool de_enable = false;
	u8 valid_node_idx = 0;
	s64 node_id;
	u32 i;

	if (!plane_stripe_cfg || !stripe_pre_scaler_cfg || !g_stripe_enable) {
		DPU_ERROR("Memory allocation failed\n");
		kfree(plane_stripe_cfg);
		kfree(stripe_pre_scaler_cfg);
		return;
	}

	dpu_plane = to_dpu_plane(plane);
	dpu_plane_state = to_dpu_plane_state(plane->state);

	if (dpu_plane_state->plane_stripe_count <= MIN_STRIPE_COUNT) {
		DPU_ERROR("writeback stripe disable");
		goto exit;
	}
	blob = drm_property_lookup_blob(plane->dev, dpu_plane_state->stripe_para_blob_id);
	if (!blob) {
		DPU_ERROR("lookup stripe blob failed, id=%llu\n",
				dpu_plane_state->stripe_para_blob_id);
		goto exit;
	}

	for (i = 0; i < dpu_plane_state->plane_stripe_count; i++) {
		memcpy(plane_stripe_cfg,
		       (struct display_rch_stripe_info *)(blob->data) + i,
		       sizeof(*plane_stripe_cfg));

		if (plane_stripe_cfg->layer_crop_rect.w != 0) {
			stripe_layer_cfg.crop_area.x1 = plane_stripe_cfg->layer_crop_rect.x;
			stripe_layer_cfg.crop_area.y1 = plane_stripe_cfg->layer_crop_rect.y;
			stripe_layer_cfg.crop_area.x2 = plane_stripe_cfg->layer_crop_rect.x +
					plane_stripe_cfg->layer_crop_rect.w - 1;
			stripe_layer_cfg.crop_area.y2 = plane_stripe_cfg->layer_crop_rect.y +
					plane_stripe_cfg->layer_crop_rect.h - 1;

			node_id = dpu_plane->plane_slice_node_id[valid_node_idx++];
			if (hw_stripe)
				hw_stripe->ops.layer_stripe_config(&hw_rch->hw, node_id, &stripe_layer_cfg, mode);
		} else {
			stripe_layer_cfg.crop_area.x1 = 0;
			stripe_layer_cfg.crop_area.y1 = 0;
			stripe_layer_cfg.crop_area.x2 = 0;
			stripe_layer_cfg.crop_area.y2 = 0;
			continue;
		}

		/* pre scaler commit */
		if (dpu_plane->color && hw_stripe) {
			color = dpu_plane->color;

			DPU_DEBUG("plane_stripe_cfg->rdma_id = %d\n", plane_stripe_cfg->rdma_id);

			if (plane_stripe_cfg->layer_scaler_enable) {
				if ((plane_stripe_cfg->layer_scaler_stripe.scaler_in_rect.h <
						plane_stripe_cfg->layer_scaler_stripe.scaler_out_rect.h) ||
				    (plane_stripe_cfg->layer_scaler_stripe.scaler_in_rect.w <
						plane_stripe_cfg->layer_scaler_stripe.scaler_out_rect.w)) {
					is_scaler_2d = true;
				} else {
					is_scaler_2d = false;
				}

				is_scaler_2d = (plane_stripe_cfg->rdma_id == RCH3) ? false : is_scaler_2d;

				if (is_scaler_2d) {
					if (!color->hw_scaler) {
						DPU_WARN("pq scaler is not enable");
						continue;
					}
					dpu_rdma_stripe_scaler_config(stripe_pre_scaler_cfg, plane_stripe_cfg);
					color->hw_scaler->ops.enable(&color->hw_scaler->hw, true);
					stripe_pre_scaler_cfg->scaler_mode = PRE_SCALER_MODE_2DV1;
					hw_stripe->ops.layer_scaler_stripe_set(&color->hw_scaler->hw, node_id, stripe_pre_scaler_cfg);
				} else {
					if (!color->hw_scaler_1d) {
						DPU_WARN("pq scaler 1d is not enable");
						continue;
					}
					dpu_rdma_stripe_scaler1d_config(stripe_pre_scaler_cfg, plane_stripe_cfg);
					color->hw_scaler_1d->ops.enable(&color->hw_scaler_1d->hw, true);
					stripe_pre_scaler_cfg->scaler_mode = PRE_SCALER_MODE_1D8x8;
					hw_stripe->ops.layer_scaler1d_stripe_set(&color->hw_scaler_1d->hw, node_id, stripe_pre_scaler_cfg);
				}
			}
			if (!color->hw_de)
				continue;
			de_enable = dpu_plane_state->color_state.prop_value[PLANE_COLOR_DE_EN].value;
			if (de_enable) {
				stripe_pre_scaler_cfg->de_input_width = plane_stripe_cfg->layer_crop_rect.w;
				stripe_pre_scaler_cfg->de_input_height = plane_stripe_cfg->layer_crop_rect.h;
				color->hw_de->ops.enable(&color->hw_de->hw, de_enable);
				hw_stripe->ops.layer_de_stripe_set(&color->hw_de->hw, node_id, stripe_pre_scaler_cfg);
			}
		}
	}
	drm_property_blob_put(blob);

exit:
	kfree(plane_stripe_cfg);
	kfree(stripe_pre_scaler_cfg);
}

static void dpu_stripe_plane_commit(struct dpu_hw_stripe *hw_stripe,
		struct drm_atomic_state *state, struct drm_plane *plane)
{
	struct dpu_plane_state *dpu_plane_state;
	struct dpu_plane *dpu_plane;
	struct dpu_hw_rch *hw_rch;
	enum rdma_extender_mode extender_mode;

	if (!g_stripe_enable)
		return;

	if (!plane || !state) {
		DPU_ERROR("invalid parameters, %pK, %pK\n",
				plane, state);
		return;
	}

	dpu_plane = to_dpu_plane(plane);
	if (!dpu_plane) {
		DPU_ERROR("invalid parameters, %pK\n", dpu_plane);
		return;
	}

	dpu_plane_state = to_dpu_plane_state(plane->state);
	if (!dpu_plane_state) {
		DPU_ERROR("invalid parameters, %pK\n", dpu_plane_state);
		return;
	}
	extender_mode = dpu_plane_state->extender_mode;

	hw_rch = dpu_plane->hw_rch;
	if (hw_rch && hw_stripe)
		dpu_plane_set_stripe_config(hw_stripe, hw_rch, plane, extender_mode);

}

void dpu_stripe_commit(struct drm_atomic_state *state)
{
	struct drm_plane_state *old_plane_state;
	struct drm_plane_state *new_plane_state;
	struct dpu_hw_stripe *hw_stripe;
	struct drm_plane *plane;
	int i;

	hw_stripe = dpu_stripe_res_init();

	for_each_oldnew_plane_in_state(state, plane, old_plane_state, new_plane_state, i)
		dpu_stripe_plane_commit(hw_stripe, state, plane);

	g_stripe_enable = false;
	dpu_stripe_res_deinit(hw_stripe);
}
