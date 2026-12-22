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

#include "dpu_res_helper.h"
#include "dpu_hw_parser.h"
#include "dpu_crtc.h"
#include "dpu_plane.h"
#include "dpu_hw_lpctrl.h"

const struct dpu_hw_res_caps_info g_dpu_hw_caps_info[] = {{
		.type = BLK_DPU_TOP,
		.parse_func = dpu_parse_common_blk,
		.hw_blk_init = dpu_hw_dpu_top_init,
		.hw_blk_deinit = dpu_hw_dpu_top_deinit,
		.prop_offset_name = "dpu-top-offset",
		.prop_len_name = "dpu-top-len",
		.blk_num = 1,
	}, {
		.type = BLK_CTL_TOP,
		.parse_func = dpu_parse_common_blk,
		.hw_blk_init = dpu_hw_ctl_top_init,
		.hw_blk_deinit = dpu_hw_ctl_top_deinit,
		.prop_offset_name = "ctl-top-offset",
		.prop_len_name = "ctl-top-len",
		.blk_num = 1,
	}, {
		.type = BLK_SCENE_CTL,
		.parse_func = dpu_parse_common_blk,
		.hw_blk_init = dpu_hw_scene_ctl_init,
		.hw_blk_deinit = dpu_hw_scene_ctl_deinit,
		.prop_offset_name = "scene-ctl-offset",
		.prop_len_name = "scene-ctl-len",
		.blk_num = 6,
	}, {
		.type = BLK_DPU_INTR,
		.parse_func = dpu_parse_common_blk,
		.hw_blk_init = dpu_hw_intr_init,
		.hw_blk_deinit = dpu_hw_intr_deinit,
		.prop_offset_name = "intr-offset",
		.prop_len_name = "intr-len",
		.blk_num = 1,
	}, {
		.type = BLK_RCH_TOP,
		.parse_func = dpu_parse_common_blk,
		.hw_blk_init = dpu_hw_rch_top_init,
		.hw_blk_deinit = dpu_hw_rch_top_deinit,
		.prop_offset_name = "rch-top-offset",
		.prop_len_name = "rch-top-len",
		.blk_num = 10,
	}, {
		.type = BLK_RCH,
		.parse_func = dpu_parse_rch,
		.hw_blk_init = dpu_hw_rch_init,
		.hw_blk_deinit = dpu_hw_rch_deinit,
		.prop_offset_name = "rch-offset",
		.prop_len_name = "rch-len",
		.blk_num = 10,
	}, {
		.type = BLK_PREPIPE_TOP,
		.parse_func = dpu_parse_prepipe_top,
		.hw_blk_init = dpu_hw_prepipe_top_init,
		.hw_blk_deinit = dpu_hw_prepipe_top_deinit,
		.prop_offset_name = "prepipe-top-offset",
		.prop_len_name = "prepipe-top-len",
		.blk_num = 10,
	}, {
		.type = BLK_PRE_SCALER,
		.parse_func = dpu_parse_pre_scaler,
		.hw_blk_init = dpu_hw_pre_scaler_init,
		.hw_blk_deinit = dpu_hw_pre_scaler_deinit,
		.prop_offset_name = "pre-scaler2d-offset",
		.prop_len_name = "pre-scaler2d-len",
		.blk_num = 3,
	}, {
		.type = BLK_TM,
		.parse_func = dpu_parse_tm,
		.hw_blk_init = dpu_hw_tm_init,
		.hw_blk_deinit = dpu_hw_tm_deinit,
		.prop_offset_name = "pre-tm-offset",
		.prop_len_name = "pre-tm-len",
		.blk_num = 10,
	}, {
		.type = BLK_PRE_HIST,
		.parse_func = dpu_parse_pre_hist,
		.hw_blk_init = dpu_hw_pre_hist_init,
		.hw_blk_deinit = dpu_hw_pre_hist_deinit,
		.prop_offset_name = "pre-hist-offset",
		.prop_len_name = "pre-hist-len",
		.blk_num = 2,
	}, {
		.type = BLK_PRE_3DLUT,
		.parse_func = dpu_parse_pre_lut3d,
		.hw_blk_init = dpu_hw_pre_3dlut_init,
		.hw_blk_deinit = dpu_hw_pre_3dlut_deinit,
		.prop_offset_name = "pre-lut3d-offset",
		.prop_len_name = "pre-lut3d-len",
		.blk_num = 2,
	}, {
		.type = BLK_PRE_SCALER_1D,
		.parse_func = dpu_parse_pre_scaler1d,
		.hw_blk_init = dpu_hw_pre_scaler_1d_init,
		.hw_blk_deinit = dpu_hw_pre_scaler_1d_deinit,
		.prop_offset_name = "pre-scaler1d-offset",
		.prop_len_name = "pre-scaler1d-len",
		.blk_num = 4,
	}, {
		.type = BLK_PRE_LTM,
		.parse_func = dpu_parse_pre_ltm,
		.hw_blk_init = dpu_hw_pre_ltm_init,
		.hw_blk_deinit = dpu_hw_pre_ltm_deinit,
		.prop_offset_name = "pre-ltm-offset",
		.prop_len_name = "pre-ltm-len",
		.blk_num = 1,
	}, {
		.type = BLK_PRE_CMLITE,
		.parse_func = dpu_parse_pre_cmlite,
		.hw_blk_init = dpu_hw_pre_cmlite_init,
		.hw_blk_deinit = dpu_hw_pre_cmlite_deinit,
		.prop_offset_name = "pre-cmlite-offset",
		.prop_len_name = "pre-cmlite-len",
		.blk_num = 2,
	}, {
		.type = BLK_PRE_DE,
		.parse_func = dpu_parse_pre_de,
		.hw_blk_init = dpu_hw_pre_de_init,
		.hw_blk_deinit = dpu_hw_pre_de_deinit,
		.prop_offset_name = "pre-de-offset",
		.prop_len_name = "pre-de-len",
		.blk_num = 2,
	}, {
		.type = BLK_PRE_HWBLUR,
		.parse_func = dpu_parse_pre_hwblur,
		.hw_blk_init = dpu_hw_pre_hwblur_init,
		.hw_blk_deinit = dpu_hw_pre_hwblur_deinit,
		.prop_offset_name = "pre-hwblur-offset",
		.prop_len_name = "pre-hwblur-len",
		.blk_num = 1,
	}, {
		.type = BLK_MIXER,
		.parse_func = dpu_parse_mixer,
		.hw_blk_init = dpu_hw_mixer_init,
		.hw_blk_deinit = dpu_hw_mixer_deinit,
		.prop_offset_name = "mixer-offset",
		.prop_len_name = "mixer-len",
		.blk_num = 6,
	}, {
		.type = BLK_OUTCTRL_PRE_CMPS,
		.parse_func = dpu_parse_outctrl_pre_cmps,
		.hw_blk_init = dpu_hw_outctrl_pre_cmps_init,
		.hw_blk_deinit = dpu_hw_outctrl_pre_cmps_deinit,
		.prop_offset_name = "outctrl-pre-comps-offset",
		.prop_len_name = "outctrl-pre-comps-len",
		.blk_num = 6,
	}, {
		.type = BLK_OUTCTRL_PRE_CMPS_SPECIAL,
		.parse_func = dpu_parse_common_blk,
		.hw_blk_init = dpu_hw_outctrl_pre_cmps_special_init,
		.hw_blk_deinit = dpu_hw_outctrl_pre_cmps_special_deinit,
		.prop_offset_name = "outctrl-pre-comps-special-offset",
		.prop_len_name = "outctrl-pre-comps-special-len",
		.blk_num = 2,
	}, {
		.type = BLK_POST_PIPE_TOP,
		.parse_func = dpu_parse_post_pipe_top,
		.hw_blk_init = dpu_hw_post_pipe_top_init,
		.hw_blk_deinit = dpu_hw_post_pipe_top_deinit,
		.prop_offset_name = "post-pipe-top-offset",
		.prop_len_name = "post-pipe-top-len",
		.blk_num = 6,
	}, {
		.type = BLK_POST_GAMMA,
		.parse_func = dpu_parse_post_gamma,
		.hw_blk_init = dpu_hw_post_gamma_init,
		.hw_blk_deinit = dpu_hw_post_gamma_deinit,
		.prop_offset_name = "post-gamma-offset",
		.prop_len_name = "post-gamma-len",
		.blk_num = 4,
	}, {
		.type = BLK_POST_3DLUT,
		.parse_func = dpu_parse_post_3dlut,
		.hw_blk_init = dpu_hw_post_3dlut_init,
		.hw_blk_deinit = dpu_hw_post_3dlut_deinit,
		.prop_offset_name = "post-lut-3d-offset",
		.prop_len_name = "post-lut-3d-len",
		.blk_num = 2,
	}, {
		.type = BLK_POST_HIST,
		.parse_func = dpu_parse_post_hist,
		.hw_blk_init = dpu_hw_post_hist_init,
		.hw_blk_deinit = dpu_hw_post_hist_deinit,
		.prop_offset_name = "post-histogram-offset",
		.prop_len_name = "post-histogram-len",
		.blk_num = 1,
	}, {
		.type = BLK_POST_SCALER,
		.parse_func = dpu_parse_post_scaler,
		.hw_blk_init = dpu_hw_post_scaler_init,
		.hw_blk_deinit = dpu_hw_post_scaler_deinit,
		.prop_offset_name = "post-scaler2d-offset",
		.prop_len_name = "post-scaler2d-len",
		.blk_num = 1,
	}, {
		.type = BLK_POST_GCE,
		.parse_func = dpu_parse_post_gce,
		.hw_blk_init = dpu_hw_post_gce_init,
		.hw_blk_deinit = dpu_hw_post_gce_deinit,
		.prop_offset_name = "post-gce-offset",
		.prop_len_name = "post-gce-len",
		.blk_num = 6,
	}, {
		.type = BLK_POST_LM,
		.parse_func = dpu_parse_post_lm,
		.hw_blk_init = dpu_hw_post_lm_init,
		.hw_blk_deinit = dpu_hw_post_lm_deinit,
		.prop_offset_name = "post-lm-offset",
		.prop_len_name = "post-lm-len",
		.blk_num = 1,
	}, {
		.type = BLK_POST_CM,
		.parse_func = dpu_parse_post_cm,
		.hw_blk_init = dpu_hw_post_cm_init,
		.hw_blk_deinit = dpu_hw_post_cm_deinit,
		.prop_offset_name = "post-cm-offset",
		.prop_len_name = "post-cm-len",
		.blk_num = 2,
	}, {
		.type = BLK_POST_LPUS,
		.parse_func = dpu_parse_post_lpus,
		.hw_blk_init = dpu_hw_post_lpus_init,
		.hw_blk_deinit = dpu_hw_post_lpus_deinit,
		.prop_offset_name = "post-lpus-offset",
		.prop_len_name = "post-lpus-len",
		.blk_num = 2,
	}, {
		.type = BLK_POST_COLOR_MATRIX,
		.parse_func = dpu_parse_post_color_matrix,
		.hw_blk_init = dpu_hw_post_color_matrix_init,
		.hw_blk_deinit = dpu_hw_post_color_matrix_deinit,
		.prop_offset_name = "post-color-matrix-offset",
		.prop_len_name = "post-color-matrix-len",
		.blk_num = 2,
	}, {
		.type = BLK_POST_DE,
		.parse_func = dpu_parse_post_de,
		.hw_blk_init = dpu_hw_post_de_init,
		.hw_blk_deinit = dpu_hw_post_de_deinit,
		.prop_offset_name = "post-de-offset",
		.prop_len_name = "post-de-len",
		.blk_num = 1,
	}, {
		.type = BLK_POST_SPR,
		.parse_func = dpu_parse_post_spr,
		.hw_blk_init = dpu_hw_post_spr_init,
		.hw_blk_deinit = dpu_hw_post_spr_deinit,
		.prop_offset_name = "post-spr-offset",
		.prop_len_name = "post-spr-len",
		.blk_num = 1,
	}, {
		.type = BLK_POST_DEMURA,
		.parse_func = dpu_parse_post_demura,
		.hw_blk_init = dpu_hw_post_demura_init,
		.hw_blk_deinit = dpu_hw_post_demura_deinit,
		.prop_offset_name = "post-demura-offset",
		.prop_len_name = "post-demura-len",
		.blk_num = 1,
	}, {
		.type = BLK_POST_DEMURA_DCMP,
		.parse_func = dpu_parse_post_demura_dcmp,
		.hw_blk_init = dpu_hw_post_demura_dcmp_init,
		.hw_blk_deinit = dpu_hw_post_demura_dcmp_deinit,
		.prop_offset_name = "post-demura-dcmp-offset",
		.prop_len_name = "post-demura-dcmp-len",
		.blk_num = 1,
	}, {
		.type = BLK_POST_DEBURIN,
		.parse_func = dpu_parse_post_deburnin,
		.hw_blk_init = dpu_hw_post_deburnin_init,
		.hw_blk_deinit = dpu_hw_post_deburnin_deinit,
		.prop_offset_name = "post-deburnin-offset",
		.prop_len_name = "post-deburnin-len",
		.blk_num = 1,
	}, {
		.type = BLK_POST_DEBURIN_DCMP,
		.parse_func = dpu_parse_post_deburnin_dcmp,
		.hw_blk_init = dpu_hw_post_deburnin_dcmp_init,
		.hw_blk_deinit = dpu_hw_post_deburnin_dcmp_deinit,
		.prop_offset_name = "post-deburnin-dcmp-offset",
		.prop_len_name = "post-deburnin-dcmp-len",
		.blk_num = 1,
	}, {
		.type = BLK_DSC,
		.parse_func = dpu_parse_common_blk,
		.hw_blk_init = dpu_hw_dsc_init,
		.hw_blk_deinit = dpu_hw_dsc_deinit,
		.prop_offset_name = "dsc-offset",
		.prop_len_name = "dsc-len",
		.blk_num = 3,
	}, {
		.type = BLK_DSC_WDMA,
		.parse_func = dpu_parse_common_blk,
		.hw_blk_init = dpu_hw_dsc_wdma_init,
		.hw_blk_deinit = dpu_hw_dsc_wdma_deinit,
		.prop_offset_name = "dsc-wdma-offset",
		.prop_len_name = "dsc-wdma-len",
		.blk_num = 1,
	}, {
		.type = BLK_DSC_RDMA,
		.parse_func = dpu_parse_common_blk,
		.hw_blk_init = dpu_hw_dsc_rdma_init,
		.hw_blk_deinit = dpu_hw_dsc_rdma_deinit,
		.prop_offset_name = "dsc-rdma-offset",
		.prop_len_name = "dsc-rdma-len",
		.blk_num = 2,
	}, {
		.type = BLK_DSC_RDMA_TOP,
		.parse_func = dpu_parse_common_blk,
		.hw_blk_init = dpu_hw_dsc_rdma_top_init,
		.hw_blk_deinit = dpu_hw_dsc_rdma_top_deinit,
		.prop_offset_name = "dsc-rdma-top-offset",
		.prop_len_name = "dsc-rdma-top-len",
		.blk_num = 1,
	}, {
		.type = BLK_DFX,
		.parse_func = dpu_parse_common_blk,
		.hw_blk_init = dpu_hw_dfx_init,
		.hw_blk_deinit = dpu_hw_dfx_deinit,
		.prop_offset_name = "dpu-dfx-offset",
		.prop_len_name = "dpu-dfx-len",
		.blk_num = 1,
	}, {
		.type = BLK_WB_TOP,
		.parse_func = dpu_parse_common_blk,
		.hw_blk_init = dpu_hw_wb_top_init,
		.hw_blk_deinit = dpu_hw_wb_top_deinit,
		.prop_offset_name = "wb-top-offset",
		.prop_len_name = "wb-top-len",
		.blk_num = 1,
	}, {
		.type = BLK_WB,
		.parse_func = dpu_parse_wb_core,
		.hw_blk_init = dpu_hw_wb_init,
		.hw_blk_deinit = dpu_hw_wb_deinit,
		.prop_offset_name = "wb-core-offset",
		.prop_len_name = "wb-core-len",
		.blk_num = 2,
	}, {
		.type = BLK_WB_SCALER,
		.parse_func = dpu_parse_common_blk,
		.hw_blk_init = dpu_hw_wb_scaler_init,
		.hw_blk_deinit = dpu_hw_wb_scaler_deinit,
		.prop_offset_name = "wb-scaler-offset",
		.prop_len_name = "wb-scaler-len",
		.blk_num = 2,
	}, {
		.type = BLK_DPU_GLB,
		.parse_func = dpu_parse_common_blk,
		.hw_blk_init = dpu_hw_glb_init,
		.hw_blk_deinit = dpu_hw_glb_deinit,
		.prop_offset_name = "glb-offset",
		.prop_len_name = "glb-len",
		.blk_num = 1,
	}, {
		.type = BLK_LPCTRL,
		.parse_func = dpu_parse_common_blk,
		.hw_blk_init = dpu_hw_lpctrl_init,
		.hw_blk_deinit = dpu_hw_lpctrl_deinit,
		.prop_offset_name = "lpctrl-offset",
		.prop_len_name = "lpctrl-len",
		.blk_num = 1,
	}
};

const int g_dpu_hw_caps_info_size = ARRAY_SIZE(g_dpu_hw_caps_info);

const struct dpu_res_reservation_table g_dpu_res_table[] = {{
		.crtc_type = DPU_CRTC_NONE,
	}, {
		.crtc_type = DPU_CRTC_PRIMARY,
		.connectors = {
			{ DRM_MODE_CONNECTOR_DSI, },
			{ DRM_MODE_CONNECTOR_DisplayPort, },
		},
	}, {
		.crtc_type = DPU_CRTC_SECONDARY,
		.connectors = {
			{ DRM_MODE_CONNECTOR_DisplayPort, },
			{ DRM_MODE_CONNECTOR_DSI, },
			{ DRM_MODE_CONNECTOR_WRITEBACK, WB_CORE_0 },
			{ DRM_MODE_CONNECTOR_WRITEBACK, WB_CORE_1 }
		},
	}, {
		.crtc_type = DPU_CRTC_THIRD,
		.connectors = {
			{ DRM_MODE_CONNECTOR_DisplayPort, },
			{ DRM_MODE_CONNECTOR_DSI, },
			{ DRM_MODE_CONNECTOR_WRITEBACK, WB_CORE_1 },
		},
	}, {
		.crtc_type = DPU_CRTC_FOURTH,
		.connectors = {
			{ DRM_MODE_CONNECTOR_DisplayPort, },
			{ DRM_MODE_CONNECTOR_DSI, },
			{ DRM_MODE_CONNECTOR_WRITEBACK, WB_CORE_0 },
			{ DRM_MODE_CONNECTOR_WRITEBACK, WB_CORE_1 },
		},
	}, {
		.crtc_type = DPU_CRTC_FIFTH,
		.connectors = {
			{ DRM_MODE_CONNECTOR_DisplayPort, },
			{ DRM_MODE_CONNECTOR_DSI, },
		},
	}, {
		.crtc_type = DPU_CRTC_SIXTH,
		.connectors = {
			{ DRM_MODE_CONNECTOR_DisplayPort, },
			{ DRM_MODE_CONNECTOR_DSI, },
		},
	},
};

const unsigned int g_dpu_res_table_size = ARRAY_SIZE(g_dpu_res_table);

static void res_dsc_reserve(struct dpu_res_mgr_ctx *ctx,
		struct dpu_crtc *dpu_crtc, u32 index, int blk_id)
{
	struct dpu_hw_blk *hw_blk;
	u32 dsc_id = DSC0_P0;

	switch (blk_id) {
	case MIXER_0:
		hw_blk = dpu_res_mgr_block_reserve_id(ctx,
				index, BLK_DSC, DSC0_P0, false);
		break;
	case MIXER_1:
		dsc_id = DSC0_P1;

		hw_blk = dpu_res_mgr_block_reserve_id(ctx,
				index, BLK_DSC, dsc_id, false);
		break;
	case MIXER_2:
		hw_blk = dpu_res_mgr_block_reserve_id(ctx,
				index, BLK_DSC, DSC1_P0, false);
		break;
	default:
		hw_blk = NULL;
		break;
	}

	if (!IS_ERR_OR_NULL(hw_blk)) {
		dpu_crtc->hw_dsc = to_dpu_hw_dsc(hw_blk);
		DPU_DEBUG("pipe[%u]: reserved dsc-%u\n", index,
				dpu_crtc->hw_dsc->hw.blk_id);
	}
}

static void res_dsc_release(struct dpu_res_mgr_ctx *ctx,
		struct dpu_crtc *dpu_crtc)
{
	if (dpu_crtc->hw_dsc) {
		dpu_res_mgr_block_release(ctx,
				&dpu_crtc->hw_dsc->hw);
		dpu_crtc->hw_dsc = NULL;
	}
}

static int res_output_ctrl_pre_cmps_reserve(struct dpu_res_mgr_ctx *ctx,
	struct dpu_crtc *dpu_crtc, u32 index, int blk_id)
{
	struct dpu_hw_blk *hw_blk_outctrl_pre_cmps;

	hw_blk_outctrl_pre_cmps = dpu_res_mgr_block_reserve_id(ctx,
			index, BLK_OUTCTRL_PRE_CMPS, blk_id, false);
	if (!IS_ERR_OR_NULL(hw_blk_outctrl_pre_cmps)) {
		dpu_crtc->hw_outctrl_pre_cmps = to_dpu_hw_outctrl_pre_cmps(hw_blk_outctrl_pre_cmps);
		DPU_DEBUG("pipe[%u]: reserved pre cmps-%u\n", index,
				dpu_crtc->hw_outctrl_pre_cmps->hw.blk_id);
		return 0;
	}
	dpu_crtc->hw_outctrl_pre_cmps = NULL;
	DPU_ERROR("pipe[%u]: failed to reserve pre cmps-%d\n", index, blk_id);
	return -EINVAL;
}

static void res_output_ctrl_pre_cmps_release(struct dpu_res_mgr_ctx *ctx,
		struct dpu_crtc *dpu_crtc)
{
	if (dpu_crtc->hw_outctrl_pre_cmps) {
		dpu_res_mgr_block_release(ctx,
				&dpu_crtc->hw_outctrl_pre_cmps->hw);
		dpu_crtc->hw_outctrl_pre_cmps = NULL;
	}
}

static int res_dscwr_reserve(struct dpu_res_mgr_ctx *ctx,
	struct dpu_crtc *dpu_crtc, u32 index, int blk_id)
{
	struct dpu_hw_blk *hw_blk;

	if (blk_id != MIXER_0) {
		DPU_DEBUG("pipe[%u]: mixer-%d skip\n", index, blk_id);
		return 0;
	}

	hw_blk = dpu_res_mgr_block_reserve(ctx,
			index, BLK_DSC_RDMA_TOP, false);
	if (IS_ERR_OR_NULL(hw_blk)) {
		DPU_ERROR("failed to reserve dsc rdma top\n");
		return -EINVAL;
	}
	dpu_crtc->hw_dsc_rdma_top = to_dpu_hw_dsc_rdma_top(hw_blk);

	hw_blk = dpu_res_mgr_block_reserve_id(ctx, index, BLK_DSC_RDMA, 0, false);
	if (IS_ERR_OR_NULL(hw_blk)) {
		DPU_ERROR("failed to reserve dsc rdma\n");
		return -EINVAL;
	}
	dpu_crtc->hw_dsc_rdma = to_dpu_hw_dsc_rdma(hw_blk);

	hw_blk = dpu_res_mgr_block_reserve_id(ctx, index, BLK_DSC_RDMA, 1, false);
	if (IS_ERR_OR_NULL(hw_blk)) {
		DPU_ERROR("failed to reserve dsc rdma demura\n");
		return -EINVAL;
	}
	dpu_crtc->hw_dsc_rdma_demura = to_dpu_hw_dsc_rdma(hw_blk);

	hw_blk = dpu_res_mgr_block_reserve(ctx, index, BLK_DSC_WDMA, false);
	if (IS_ERR_OR_NULL(hw_blk)) {
		DPU_ERROR("failed to reserve dsc wdma\n");
		return -EINVAL;
	}
	dpu_crtc->hw_dsc_wdma = to_dpu_hw_dsc_wdma(hw_blk);

	DPU_DEBUG("pipe[%u]: mixer-%d reserved dscwr\n", index, blk_id);
	return 0;
}

static void res_dscwr_release(struct dpu_res_mgr_ctx *ctx,
		struct dpu_crtc *dpu_crtc)
{
	if (dpu_crtc->hw_dsc_rdma_top) {
		dpu_res_mgr_block_release(ctx, &dpu_crtc->hw_dsc_rdma_top->hw);
		dpu_crtc->hw_dsc_rdma_top = NULL;
	}

	if (dpu_crtc->hw_dsc_rdma) {
		dpu_res_mgr_block_release(ctx, &dpu_crtc->hw_dsc_rdma->hw);
		dpu_crtc->hw_dsc_rdma = NULL;
	}

	if (dpu_crtc->hw_dsc_rdma_demura) {
		dpu_res_mgr_block_release(ctx, &dpu_crtc->hw_dsc_rdma_demura->hw);
		dpu_crtc->hw_dsc_rdma_demura = NULL;
	}

	if (dpu_crtc->hw_dsc_wdma) {
		dpu_res_mgr_block_release(ctx, &dpu_crtc->hw_dsc_wdma->hw);
		dpu_crtc->hw_dsc_wdma = NULL;
	}
}

static int post_pipe_res_reserve_o3(struct dpu_res_mgr_ctx *ctx,
		struct dpu_crtc *dpu_crtc, u32 index, int blk_id)
{
	if (!ctx || !dpu_crtc) {
		DPU_ERROR("invalid param %pK %pK\n", ctx, dpu_crtc);
		return -EINVAL;
	}

	int ret;

	ret = res_output_ctrl_pre_cmps_reserve(ctx, dpu_crtc, index, blk_id);
	if (ret) {
		DPU_ERROR("failed to reserve output ctrl pre cmps\n");
		return ret;
	}

	ret = res_dscwr_reserve(ctx, dpu_crtc, index, blk_id);
	if (ret) {
		DPU_ERROR("failed to reserve dscwr\n");
		return ret;
	}

	res_dsc_reserve(ctx, dpu_crtc, index, blk_id);

	return 0;
}

static void post_pipe_res_release_o3(struct dpu_res_mgr_ctx *ctx,
		struct dpu_crtc *dpu_crtc)
{
	if (!ctx || !dpu_crtc) {
		DPU_ERROR("invalid param %pK %pK\n", ctx, dpu_crtc);
		return;
	}

	res_dsc_release(ctx, dpu_crtc);
	res_dscwr_release(ctx, dpu_crtc);
	res_output_ctrl_pre_cmps_release(ctx, dpu_crtc);
}

static int global_res_reserve_o3(struct dpu_res_mgr_ctx *ctx,
	struct dpu_virt_ctrl *virt_ctrl)
{
	struct dpu_hw_blk *hw_blk;
	int i;

	if (!ctx || !virt_ctrl) {
		DPU_ERROR("invalid param %pK %pK\n", ctx, virt_ctrl);
		return -EINVAL;
	}

	hw_blk = dpu_res_mgr_block_reserve(ctx,
			VIRTUAL_CTRL_PIPE_ID, BLK_DFX, false);
	if (IS_ERR_OR_NULL(hw_blk)) {
		DPU_ERROR("failed to reserve dfx\n");
		return PTR_ERR(hw_blk);
	}
	virt_ctrl->hw_dfx = to_dpu_hw_dfx(hw_blk);

	hw_blk = dpu_res_mgr_block_reserve_id(ctx,
			VIRTUAL_CTRL_PIPE_ID, BLK_OUTCTRL_PRE_CMPS_SPECIAL, 0, false);
	if (IS_ERR_OR_NULL(hw_blk)) {
		DPU_ERROR("failed to reserve outctrl pre0 cmps0 special\n");
		return -EINVAL;
	}
	virt_ctrl->hw_pre0_cmps0 = to_dpu_hw_outctrl_pre_cmps_special(hw_blk);

	hw_blk = dpu_res_mgr_block_reserve_id(ctx,
			VIRTUAL_CTRL_PIPE_ID, BLK_OUTCTRL_PRE_CMPS_SPECIAL, 1, false);
	if (IS_ERR_OR_NULL(hw_blk)) {
		DPU_ERROR("failed to reserve pre1 cmps1 special\n");
		return -EINVAL;
	}
	virt_ctrl->hw_pre1_cmps1 = to_dpu_hw_outctrl_pre_cmps_special(hw_blk);

	hw_blk = dpu_res_mgr_block_reserve(ctx,
			VIRTUAL_CTRL_PIPE_ID, BLK_LPCTRL, false);
	if (IS_ERR_OR_NULL(hw_blk)) {
		DPU_ERROR("failed to reserve lpctrl\n");
		return -EINVAL;
	}
	virt_ctrl->hw_lpctrl = to_dpu_hw_lpctrl(hw_blk);

	for (i = 0; i < MAX_PIPELINE_COUNT; i++) {
		memcpy(&virt_ctrl->virt_hw_pre0_cmps0[i], virt_ctrl->hw_pre0_cmps0,
				sizeof(struct dpu_hw_outctrl_pre_cmps_special));
		memcpy(&virt_ctrl->virt_hw_pre1_cmps1[i], virt_ctrl->hw_pre1_cmps1,
				sizeof(struct dpu_hw_outctrl_pre_cmps_special));
		memcpy(&virt_ctrl->virt_hw_lpctrl[i], virt_ctrl->hw_lpctrl,
				sizeof(struct dpu_hw_lpctrl));
	}

	return 0;
}

static void global_res_release_o3(struct dpu_res_mgr_ctx *ctx,
		struct dpu_virt_ctrl *virt_ctrl)
{
	if (!ctx || !virt_ctrl) {
		DPU_ERROR("invalid param %pK %pK\n", ctx, virt_ctrl);
		return;
	}

	if (virt_ctrl->hw_pre0_cmps0) {
		dpu_res_mgr_block_release(ctx,
				&virt_ctrl->hw_pre0_cmps0->hw);
		virt_ctrl->hw_pre0_cmps0 = NULL;
	}

	if (virt_ctrl->hw_pre1_cmps1) {
		dpu_res_mgr_block_release(ctx,
				&virt_ctrl->hw_pre1_cmps1->hw);
		virt_ctrl->hw_pre1_cmps1 = NULL;
	}

	if (virt_ctrl->hw_lpctrl) {
		dpu_res_mgr_block_release(ctx,
				&virt_ctrl->hw_lpctrl->hw);
		virt_ctrl->hw_lpctrl = NULL;
	}
}

static int get_mixer_feature_o3(struct drm_crtc *crtc,
		unsigned long crtc_type,
		unsigned long *feature)
{
	struct dpu_crtc_state *crtc_state;
	struct dpu_crtc *dpu_crtc;

	if (!crtc || !feature) {
		DPU_ERROR("invalid param %pK %pK\n", crtc, feature);
		return -EINVAL;
	}

	dpu_crtc = to_dpu_crtc(crtc);
	crtc_state = to_dpu_crtc_state(crtc->state);

	switch (crtc_type) {
	case DPU_CRTC_PRIMARY:
		*feature = MIXER_PRIMARY;
		break;
	case DPU_CRTC_SECONDARY:
		*feature = MIXER_SECONDARY;
		break;
	case DPU_CRTC_THIRD:
		*feature = MIXER_THIRD;
		break;
	case DPU_CRTC_FOURTH:
		*feature = MIXER_FOURTH;
		break;
	case DPU_CRTC_FIFTH:
		*feature = MIXER_FIFTH;
		break;
	case DPU_CRTC_SIXTH:
		*feature = MIXER_SIXTH;
		break;

	default:
		DPU_ERROR("unsupported crtc type %lu\n", crtc_type);
		return -EINVAL;
	}

	dpu_crtc->type = crtc_type;

	DPU_DEBUG("crtc type %lu, mixer feature %lx\n", crtc_type, *feature);

	return 0;
}

static void get_postpq_blk_id_o3(u32 mixer_id,
		struct dpu_post_color_blks *blks)
{
	blks->postpipe_id = -1;
	blks->gce_id = -1;
	blks->lm_id = -1;
	blks->cm_id = -1;
	blks->scale_id = -1;
	blks->de_id = -1;
	blks->lut3d_id = -1;

	blks->colormatrix_id = -1;
	blks->usergamma_id = -1;
	blks->lpus_id = -1;
	blks->spr_id = -1;
	blks->hist_id = -1;
	blks->demura_id = -1;
	blks->demura_dcmp_id = -1;
	blks->deburnin_id = -1;
	blks->deburnin_dcmp_id = -1;

	blks->acad_id = -1;
	blks->postpqtop_id = -1;
	blks->postpreproc_id = -1;

	switch (mixer_id) {
	case MIXER_0:
		blks->postpipe_id = mixer_id;
		blks->gce_id = mixer_id;
		blks->lm_id = mixer_id;
		blks->cm_id = mixer_id;
		blks->scale_id = mixer_id;
		blks->de_id = mixer_id;
		blks->lut3d_id = mixer_id;
		blks->colormatrix_id = mixer_id;
		blks->lpus_id = mixer_id;
		blks->spr_id = mixer_id;
		blks->hist_id = mixer_id;
		blks->demura_id = mixer_id;
		blks->demura_dcmp_id = mixer_id;
		blks->deburnin_id = mixer_id;
		blks->deburnin_dcmp_id = mixer_id;
		break;
	case MIXER_1:
		blks->postpipe_id = mixer_id;
		blks->gce_id = mixer_id;
		blks->cm_id = mixer_id;
		blks->lut3d_id = mixer_id;
		blks->colormatrix_id = mixer_id;
		blks->lpus_id = mixer_id;
		break;
	case MIXER_2:
		blks->postpipe_id = mixer_id;
		blks->gce_id = mixer_id;
		blks->usergamma_id = mixer_id;
		break;
	case MIXER_3:
		blks->postpipe_id = mixer_id;
		blks->gce_id = mixer_id;
		blks->usergamma_id = mixer_id;
		break;
	case MIXER_4:
		blks->postpipe_id = mixer_id;
		blks->gce_id = mixer_id;
		blks->usergamma_id = mixer_id;
		break;
	case MIXER_5:
		blks->postpipe_id = mixer_id;
		blks->gce_id = mixer_id;
		blks->usergamma_id = mixer_id;
		break;
	default:
		break;
	}
}

static void get_prepq_blk_id_o3(u32 rch_id,
		struct dpu_plane_color_blks *blks)
{
	blks->prepipe_id = rch_id;
	blks->scaler_id = -1;
	blks->lut3d_id = -1;
	blks->hist_id = -1;
	blks->cmlite_id = -1;
	blks->ltm_id = -1;
	blks->de_id = -1;
	blks->scaler1d_id = -1;
	blks->hwblur_id = -1;

	switch (rch_id) {
	case RCH_V_0:
		blks->scaler_id = RCH_V_0;
		blks->lut3d_id = RCH_V_0;
		blks->hist_id = RCH_V_0;
		blks->scaler1d_id = RCH_V_0;
		blks->de_id = RCH_V_0;
		blks->cmlite_id = RCH_V_0;
		break;
	case RCH_V_1:
		blks->scaler1d_id = RCH_V_1;
		blks->hwblur_id = RCH_V_1;
		break;
	case RCH_V_2:
		blks->scaler_id = RCH_V_2;
		blks->scaler1d_id = RCH_V_2;
		blks->lut3d_id = RCH_V_2;
		blks->hist_id = RCH_V_2;
		blks->de_id = RCH_V_2;
		blks->cmlite_id = RCH_V_2;
		blks->ltm_id = RCH_V_2;
		break;
	case RCH_V_3:
		blks->scaler_id = RCH_V_3;
		blks->scaler1d_id = RCH_V_3;
		break;
	default:
		break;
	}
}

static u32 get_rch_axi_id_o3(u32 rch_id, u32 axi_id)
{
	u32 axi_port_cfg = 0;

	LAYER_DEBUG("axi_id %u\n", axi_id);

	if (rch_id < RCH_G_4) {
		switch (axi_id) {
		case RDMA_AXI_0:
			axi_port_cfg = 0;
			break;
		case RDMA_AXI_1:
			axi_port_cfg = 1;
			break;
		case RDMA_AXI_2:
			axi_port_cfg = 2;
			break;
		default:
			DPU_WARN("invalid axi %u for rch %u\n", axi_id, rch_id);
			axi_port_cfg = 0;
			break;
		}
	} else {
		switch (axi_id) {
		case RDMA_AXI_3:
			axi_port_cfg = 0;
			break;
		case RDMA_AXI_4:
			axi_port_cfg = 1;
			break;
		default:
			DPU_WARN("invalid axi %u for rch %u\n", axi_id, rch_id);
			axi_port_cfg = 0;
			break;
		}
	}

	return axi_port_cfg;
}

static struct dpu_res_mgr_platform_ops platform_ops_o3 = {
	.post_pipe_res_reserve = post_pipe_res_reserve_o3,
	.post_pipe_res_release = post_pipe_res_release_o3,
	.global_res_reserve = global_res_reserve_o3,
	.global_res_release = global_res_release_o3,
	.get_mixer_feature = get_mixer_feature_o3,
	.get_postpq_blk_id = get_postpq_blk_id_o3,
	.get_prepq_blk_id = get_prepq_blk_id_o3,
	.get_rch_axi_id = get_rch_axi_id_o3,
};

void dpu_res_mgr_register_platform_ops(struct dpu_res_mgr_ctx *ctx)
{
	if (!ctx) {
		DPU_ERROR("invalid param %pK\n", ctx);
		return;
	}

	ctx->platform_ops = &platform_ops_o3;
}
