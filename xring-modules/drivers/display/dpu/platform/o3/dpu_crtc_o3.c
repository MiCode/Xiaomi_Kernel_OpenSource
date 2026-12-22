// SPDX-License-Identifier: GPL-2.0-only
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

#include <drm/drm_atomic_helper.h>
#include <drm/drm_crtc_helper.h>
#include <drm/drm_atomic.h>

#include "dpu_hw_post_pipe_top.h"
#include "dpu_hw_outctrl_pre_cmps_special.h"
#include "dpu_hw_outctrl_pre_cmps.h"
#include "dpu_crtc.h"
#include "dpu_kms.h"
#include "dpu_dbg.h"

static const struct dsc_crossbar_cfg crossbar_table[] = {
	[MIXER0_DSC0P0_PQ0] = {
		"mixer0_dsc0p0_pq0",
		MIXERID_0,
		DSC0_PORT0,
		PQ_0,
	},
	[MIXER0_DSC0P1_PQ1] = {
		"mixer0_dsc0p1_pq1",
		MIXERID_0,
		DSC0_PORT1,
		PQ_1,
	},
	[MIXER1_DSC0P0_PQ0] = {
		"mixer1_dsc0p0_pq0",
		MIXERID_1,
		DSC0_PORT0,
		PQ_0,
	},
	[MIXER1_DSC0P1_PQ1] = {
		"mixer1_dsc0p1_pq1",
		MIXERID_1,
		DSC0_PORT1,
		PQ_1,
	},
	[MIXER1_DSC1_PQ2] = {
		"mixer1_dsc1_pq2",
		MIXERID_1,
		DSC1_PORT0,
		PQ_2,
	},
	[MIXER2_DSC1_PQ2] = {
		"mixer2_dsc1_pq2",
		MIXERID_2,
		DSC1_PORT0,
		PQ_2,
	},
	[MIXER3_PQ3] = {
		"mixer3_pq3",
		MIXERID_3,
		DSC_PORT_NONE,
		PQ_3,
	},
	[MIXER4_PQ4] = {
		"mixer4_pq4",
		MIXERID_4,
		DSC_PORT_NONE,
		PQ_4,
	},
	[MIXER5_PQ5] = {
		"mixer5_pq5",
		MIXERID_5,
		DSC_PORT_NONE,
		PQ_5,
	},
};

void dpu_crtc_outctrl_cfg(struct drm_crtc *crtc, struct post_pipe_cfg *cfg)
{
	struct dpu_hw_outctrl_pre_cmps_special *pre0_cmps0_special;
	struct dpu_hw_outctrl_pre_cmps_special *pre1_cmps1_special;
	struct dpu_hw_outctrl_pre_cmps *pre_cmps;
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_crtc *dpu_crtc;
	struct dpu_kms *dpu_kms;
	struct dpu_virt_pipeline *virt_pipeline;

	dpu_crtc = to_dpu_crtc(crtc);
	pre_cmps = dpu_crtc->hw_outctrl_pre_cmps;
	dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
	dpu_kms = dpu_drm_dev->dpu_kms;
	virt_pipeline = &dpu_kms->virt_pipeline[drm_crtc_index(crtc)];
	pre0_cmps0_special = &dpu_kms->virt_ctrl.virt_hw_pre0_cmps0[drm_crtc_index(crtc)];
	pre1_cmps1_special = &dpu_kms->virt_ctrl.virt_hw_pre1_cmps1[drm_crtc_index(crtc)];

	if (!pre_cmps || !pre0_cmps0_special || !pre1_cmps1_special)
		return;

	/* INSPECT_EN CROP_EN  OUTCTRL_SIZE PACK_DATA_FORMAT for specificed road */
	pre_cmps->ops.port_config(&pre_cmps->hw, cfg);

	if (cfg->debug_ctrl.tpg_tmg_test)
		pre0_cmps0_special->ops.tpg_tmg_test_enable(&pre0_cmps0_special->hw, cfg);

	if (cfg->debug_ctrl.split_en) {
		pre0_cmps0_special->ops.sbs_cfg(&pre0_cmps0_special->hw, cfg);
		pre0_cmps0_special->ops.dsc_enable(&pre0_cmps0_special->hw, cfg);
		return;
	}

	DPU_DEBUG("dsc_port0_en = %d, dsc_port1_en = %d\n", cfg->dsc_cfg.dsc_port0_en, cfg->dsc_cfg.dsc_port1_en);

	switch (cfg->mixer_id) {
	case MIXERID_0:
		/* to do : g_dpu_outctrl_debug process fix */
		cfg->dsc_crossbar_cfg = crossbar_table[MIXER0_DSC0P0_PQ0];
		/* dsc router */
		pre0_cmps0_special->ops.dsc_crossbar_config(&pre0_cmps0_special->hw, cfg);
		pre0_cmps0_special->ops.dsc_enable(&pre0_cmps0_special->hw, cfg);

		break;
	case MIXERID_1:
		cfg->dsc_crossbar_cfg = crossbar_table[MIXER1_DSC0P1_PQ1];

		if (cfg->dsc_crossbar_cfg.dsc_port_type == DSC1_PORT0) {
			pre1_cmps1_special->ops.dsc_crossbar_config(&pre1_cmps1_special->hw, cfg);
			pre1_cmps1_special->ops.dsc_enable(&pre1_cmps1_special->hw, cfg);
		} else {
			pre0_cmps0_special->ops.dsc_crossbar_config(&pre0_cmps0_special->hw, cfg);
			pre0_cmps0_special->ops.dsc_enable(&pre0_cmps0_special->hw, cfg);
		}

		break;
	case MIXERID_2:
		cfg->dsc_crossbar_cfg = crossbar_table[MIXER2_DSC1_PQ2];
		if (pre1_cmps1_special) {
			pre1_cmps1_special->ops.dsc_crossbar_config(&pre1_cmps1_special->hw, cfg);
			pre1_cmps1_special->ops.dsc_enable(&pre1_cmps1_special->hw, cfg);
		}
		break;
	case MIXERID_3:
		cfg->dsc_crossbar_cfg = crossbar_table[MIXER3_PQ3];
		break;
	case MIXERID_4:
		cfg->dsc_crossbar_cfg = crossbar_table[MIXER4_PQ4];
		break;
	case MIXERID_5:
		cfg->dsc_crossbar_cfg = crossbar_table[MIXER5_PQ5];
		break;
	default:
		DPU_WARN("invalid crtc type for dsc crossbar\n");
		break;
	}

	/* tmg router */
	if (!virt_pipeline->is_offline)
		pre0_cmps0_special->ops.obuf_crossbar_config(&pre0_cmps0_special->hw, cfg);
}

static void post_pipe_config_o3(struct drm_crtc *crtc, struct post_pipe_cfg *cfg)
{
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;
	struct dpu_hw_mixer *hw_mixer;
	struct dpu_crtc *dpu_crtc;
	struct dpu_crtc_state *dpu_crtc_state;

	if (!crtc || !cfg) {
		DPU_ERROR("invalid param %pK %pK\n", crtc, cfg);
		return;
	}

	dpu_crtc = to_dpu_crtc(crtc);
	hw_post_pipe_top = dpu_crtc->hw_post_pipe_top;
	hw_mixer = dpu_crtc->hw_mixer;
	dpu_crtc_state = to_dpu_crtc_state(crtc->state);

	if (!hw_post_pipe_top || !hw_mixer) {
		DPU_DEBUG("no post pipe hardware\n");
		return;
	}

	dpu_crtc_outctrl_cfg(crtc, cfg);
}

static void post_pipe_status_dump_o3(struct drm_crtc *crtc)
{
	struct dpu_hw_outctrl_pre_cmps_special *pre0_cmps0_special;
	struct dpu_hw_outctrl_pre_cmps_special *pre1_cmps1_special;
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_crtc *dpu_crtc;
	struct dpu_kms *dpu_kms;

	dpu_crtc = to_dpu_crtc(crtc);
	dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
	dpu_kms = dpu_drm_dev->dpu_kms;
	pre0_cmps0_special = &dpu_kms->virt_ctrl.virt_hw_pre0_cmps0[drm_crtc_index(crtc)];
	pre1_cmps1_special = &dpu_kms->virt_ctrl.virt_hw_pre1_cmps1[drm_crtc_index(crtc)];

	pre0_cmps0_special->ops.outctrl_status_dump(&pre0_cmps0_special->hw, &pre1_cmps1_special->hw);
}

static struct dpu_crtc_platform_ops crtc_platform_ops_o3 = {
	.post_pipe_config = post_pipe_config_o3,
	.post_pipe_status_dump = post_pipe_status_dump_o3,
};

int dpu_crtc_register_platform_ops(struct drm_crtc *crtc)
{
	struct dpu_crtc *dpu_crtc;

	if (!crtc) {
		DPU_ERROR("invalid parameters, %pK\n", crtc);
		return -EINVAL;
	}

	dpu_crtc = to_dpu_crtc(crtc);
	dpu_crtc->platform_ops = &crtc_platform_ops_o3;

	return 0;
}
