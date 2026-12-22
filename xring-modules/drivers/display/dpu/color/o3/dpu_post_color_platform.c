// SPDX-License-Identifier: GPL-2.0-only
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

#include <display/xring_dpu_color.h>
#include "dpu_post_color.h"
#include "dpu_crtc.h"
#include "dpu_kms.h"
#include "dpu_log.h"
#include "dpu_hw_intr_ops.h"
#include "dpu_power_mgr.h"

#include "dpu_hw_base_ops.h"
#include "dpu_hw_post_gamma.h"
#include "dpu_hw_post_3dlut.h"
#include "dpu_hw_postpq_top.h"
#include "dpu_hw_postpre_proc.h"
#include "dpu_hw_post_hist.h"
#include "dpu_hw_post_scaler.h"
#include "dpu_hw_post_pipe_top.h"
#include "dpu_hw_post_color_matrix.h"
#include "dpu_hw_post_gce.h"
#include "dpu_hw_post_lm.h"
#include "dpu_hw_post_cm.h"
#include "dpu_hw_post_lpus.h"
#include "dpu_hw_post_de.h"
#include "dpu_hw_post_spr.h"
#include "dpu_hw_post_demura.h"
#include "dpu_hw_post_demura_dcmp.h"
#include "dpu_hw_post_deburnin.h"
#include "dpu_hw_post_deburnin_dcmp.h"
#include "dpu_hw_post_rc.h"
#include "dpu_hw_post_inspect.h"
#include "dpu_res_mgr.h"

void postpq_prop_create_funcs_init(postpq_prop_create_func_t *func)
{
	func[POSTPQ_PRE_PROC] = postpq_ltm_create_property;
	func[POSTPQ_TOP] = postpq_pq_top_create_property;
	func[POSTPQ_DPP_3DLUT] = postpq_dpp_3dlut_create_property_o3;
	func[POSTPQ_DPP_GAMMA] = postpq_dpp_gamma_create_property;
	func[POSTPQ_HIST] = postpq_hist_create_property;
	func[POSTPQ_SCALER] = postpq_scaler_create_property_o3;
	func[POSTPQ_RC] = postpq_rc_create_property;
	func[POSTPQ_COLOR_MATRIX] = postpq_color_matrix_create_property;
	func[POSTPQ_DEMURA] = postpq_demura_create_property;
	func[POSTPQ_DEBURN_IN] = postpq_deburnin_create_property;
	func[POSTPQ_SPR] = postpq_spr_create_property;
	func[POSTPQ_DE] = postpq_de_create_property;
	func[POSTPQ_CM] = postpq_cm_create_property;
	func[POSTPQ_LM] = postpq_lm_create_property;
	func[POSTPQ_GCE] = postpq_gce_create_property;
	func[POSTPQ_LPUS] = postpq_lpus_create_property;
	func[POSTPQ_INSPECT] = postpq_inspect_create_property;
}

void postpq_feature_commit_funcs_init(postpq_feature_commit_func_t *func)
{
	func[DPU_CRTC_POSTPQ_USR_GAMMA_EN] = postpq_usr_gamma_enable;
	func[DPU_CRTC_POSTPQ_USR_GAMMA] = postpq_usr_gamma_commit;
	func[DPU_CRTC_POSTPQ_3DLUT_EN] = postpq_3dlut_enable;
	func[DPU_CRTC_POSTPQ_3DLUT] = postpq_3dlut_commit;
	func[DPU_CRTC_POSTPQ_R2Y_EN] = postpq_r2y_enable_o3;
	func[DPU_CRTC_POSTPQ_R2Y] = postpq_r2y_commit_o3;
	func[DPU_CRTC_POSTPQ_SCALER_EN] = postpq_scaler_enable_o3;
	func[DPU_CRTC_POSTPQ_SCALER] = postpq_scaler_commit_o3;
	func[DPU_CRTC_POSTPQ_DITHER_LITE_EN] = postpq_dither_lite_enable;
	func[DPU_CRTC_POSTPQ_Y2R_EN] = postpq_y2r_enable_o3;
	func[DPU_CRTC_POSTPQ_Y2R] = postpq_y2r_commit_o3;
	func[DPU_CRTC_POSTPQ_CSC_MATRIX_EN] = postpq_csc_matrix_enable;
	func[DPU_CRTC_POSTPQ_CSC_MATRIX] = postpq_csc_matrix_commit;
	func[DPU_CRTC_POSTPQ_DITHER_EN] = postpq_dither_enable;
	func[DPU_CRTC_POSTPQ_DITHER] = postpq_dither_commit_o3;
	func[DPU_CRTC_POSTPQ_LTM_EN] = postpq_ltm_enable;
	func[DPU_CRTC_POSTPQ_LTM] = postpq_ltm_commit;
	func[DPU_CRTC_POSTPQ_MUL_MATRIX_EN] = postpq_mul_matrix_enable;
	func[DPU_CRTC_POSTPQ_MUL_MATRIX] = postpq_mul_matrix_commit_o3;
	func[DPU_CRTC_POSTPQ_HIST_READ_MODE] = postpq_hist_enable;
	func[DPU_CRTC_POSTPQ_HIST] = postpq_hist_commit;
	func[DPU_CRTC_POSTPQ_RC_REGION] = postpq_rc_enable;
	func[DPU_CRTC_POSTPQ_RC] = postpq_rc_commit;
	func[DPU_CRTC_POSTPQ_COLOR_MATRIX_EN] = postpq_color_matrix_enable;
	func[DPU_CRTC_POSTPQ_COLOR_MATRIX] = postpq_color_matrix_commit;
	func[DPU_CRTC_POSTPQ_DEMURA_EN] = postpq_demura_enable;
	func[DPU_CRTC_POSTPQ_DEMURA] = postpq_demura_commit;
	func[DPU_CRTC_POSTPQ_DEBURNIN_EN] = postpq_deburn_in_enable;
	func[DPU_CRTC_POSTPQ_DEBURNIN] = postpq_deburn_in_commit;
	func[DPU_CRTC_POSTPQ_SPR_EN] = postpq_spr_enable;
	func[DPU_CRTC_POSTPQ_SPR] = postpq_spr_commit;
	func[DPU_CRTC_POSTPQ_DE_EN] = postpq_de_enable;
	func[DPU_CRTC_POSTPQ_DE] = postpq_de_commit;
	func[DPU_CRTC_POSTPQ_CM_EN] = postpq_cm_enable;
	func[DPU_CRTC_POSTPQ_CM] = postpq_cm_commit;
	func[DPU_CRTC_POSTPQ_LM_EN] = postpq_lm_enable;
	func[DPU_CRTC_POSTPQ_LM] = postpq_lm_commit;
	func[DPU_CRTC_POSTPQ_GCE_EN] = postpq_gce_enable;
	func[DPU_CRTC_POSTPQ_GCE] = postpq_gce_commit;
	func[DPU_CRTC_POSTPQ_LPUS_EN] = postpq_lpus_enable;
	func[DPU_CRTC_POSTPQ_LPUS] = postpq_lpus_commit;
	func[DPU_CRTC_POSTPQ_INSPECT_EN] = postpq_inspect_enable;
	func[DPU_CRTC_POSTPQ_INSPECT] = postpq_inspect_commit;
}

void postpq_feature_enable(struct drm_crtc *crtc, struct color_postpq *postpq)
{
	struct dpu_hw_postpq_top *postpq_top = to_dpu_hw_post_feature(HW_POST_PQ_TOP, postpq);
	struct dpu_hw_postpre_proc *pre_proc = to_dpu_hw_post_feature(HW_POST_PRE_PROC, postpq);
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;
	struct postpq_feature_ctrl ctrl_info;
	struct dpu_crtc *dpu_crtc;

	ctrl_info.lp_enable = is_dpu_lp_enabled(DPU_LP_SRAM_LP_ENABLE);
	ctrl_info.enabled_features = postpq->enabled_features;

	if (postpq_top)
		postpq_top->ops.feature_enable(&postpq_top->hw, &ctrl_info);

	if (pre_proc)
		pre_proc->ops.feature_enable(&pre_proc->hw, &ctrl_info);

	dpu_crtc = to_dpu_crtc(crtc);
	hw_post_pipe_top = dpu_crtc->hw_post_pipe_top;

	if (hw_post_pipe_top) {
		if (postpq->enabled_features & BIT(DPU_CRTC_POSTPQ_RC_REGION))
			hw_post_pipe_top->ops.rc_enable(&hw_post_pipe_top->hw,
					crtc->state->mode.hdisplay, crtc->state->mode.vdisplay, true);
		else
			hw_post_pipe_top->ops.rc_enable(&hw_post_pipe_top->hw,
					crtc->state->mode.hdisplay, crtc->state->mode.vdisplay, false);

		if (postpq->enabled_features & BIT(DPU_CRTC_POSTPQ_MUL_MATRIX_EN))
			hw_post_pipe_top->ops.mul_matrix_enable(&hw_post_pipe_top->hw, true);
		else
			hw_post_pipe_top->ops.mul_matrix_enable(&hw_post_pipe_top->hw, false);

		if (postpq->enabled_features & BIT(DPU_CRTC_POSTPQ_DITHER_EN))
			hw_post_pipe_top->ops.dither_enable(&hw_post_pipe_top->hw, true);
		else
			hw_post_pipe_top->ops.dither_enable(&hw_post_pipe_top->hw, false);

		if (postpq->enabled_features & BIT(DPU_CRTC_POSTPQ_R2Y_EN))
			hw_post_pipe_top->ops.r2y_enable(&hw_post_pipe_top->hw, true);
		else
			hw_post_pipe_top->ops.r2y_enable(&hw_post_pipe_top->hw, false);

		if (postpq->enabled_features & BIT(DPU_CRTC_POSTPQ_Y2R_EN))
			hw_post_pipe_top->ops.y2r_enable(&hw_post_pipe_top->hw, true);
		else
			hw_post_pipe_top->ops.y2r_enable(&hw_post_pipe_top->hw, false);
	}

	postpq->lut3d_tag.switched = false;
	postpq->usrgma_tag.switched = false;
}

void postpq_module_flush_funcs_init(postpq_module_flush_func_t *func)
{
	func[POSTPQ_DPP_GAMMA] = postpq_usr_gamma_flush;
	func[POSTPQ_DPP_3DLUT] = postpq_3dlut_flush_v1;
	func[POSTPQ_TOP] = postpq_top_flush;
	func[POSTPQ_PRE_PROC] = postpq_pre_proc_flush;
	func[POSTPQ_HIST] = postpq_hist_flush;
	func[POSTPQ_SCALER] = postpq_scaler_flush;
	func[POSTPQ_LM] = postpq_lm_flush;
	func[POSTPQ_GCE] = postpq_gce_flush;
	func[POSTPQ_SPR] = postpq_spr_flush;
	func[POSTPQ_DE] = postpq_de_flush;
	func[POSTPQ_CM] = postpq_cm_flush;
	func[POSTPQ_LPUS] = postpq_lpus_flush;
}

void postpq_module_init_funcs_init(postpq_module_init_func_t *func)
{
	func[(POSTPQ_TOP)] = (postpq_top_init);
}

int to_postpq_module_idx(u32 feature)
{
	int idx = -1;

	switch (feature) {
	case DPU_CRTC_POSTPQ_LTM_EN:
	case DPU_CRTC_POSTPQ_LTM:
	case DPU_CRTC_POSTPQ_MUL_MATRIX_EN:
	case DPU_CRTC_POSTPQ_MUL_MATRIX:
		idx = POSTPQ_PRE_PROC;
		break;
	case DPU_CRTC_POSTPQ_3DLUT_EN:
	case DPU_CRTC_POSTPQ_3DLUT:
		idx = POSTPQ_DPP_3DLUT;
		break;
	case DPU_CRTC_POSTPQ_USR_GAMMA_EN:
	case DPU_CRTC_POSTPQ_USR_GAMMA:
		idx = POSTPQ_DPP_GAMMA;
		break;
	case DPU_CRTC_POSTPQ_HIST_READ_MODE:
	case DPU_CRTC_POSTPQ_HIST:
		idx = POSTPQ_HIST;
		break;
	case DPU_CRTC_POSTPQ_SCALER_EN:
	case DPU_CRTC_POSTPQ_SCALER:
		idx = POSTPQ_SCALER;
		break;
	case DPU_CRTC_POSTPQ_DE_EN:
	case DPU_CRTC_POSTPQ_DE:
		idx = POSTPQ_DE;
		break;
	case DPU_CRTC_POSTPQ_R2Y_EN:
	case DPU_CRTC_POSTPQ_R2Y:
	case DPU_CRTC_POSTPQ_DITHER_LITE_EN:
	case DPU_CRTC_POSTPQ_Y2R_EN:
	case DPU_CRTC_POSTPQ_Y2R:
	case DPU_CRTC_POSTPQ_CSC_MATRIX_EN:
	case DPU_CRTC_POSTPQ_CSC_MATRIX:
	case DPU_CRTC_POSTPQ_DITHER_EN:
	case DPU_CRTC_POSTPQ_DITHER:
		idx = POSTPQ_TOP;
		break;
	case DPU_CRTC_POSTPQ_COLOR_MATRIX_EN:
	case DPU_CRTC_POSTPQ_COLOR_MATRIX:
		idx = POSTPQ_COLOR_MATRIX;
		break;
	case DPU_CRTC_POSTPQ_DEMURA_EN:
	case DPU_CRTC_POSTPQ_DEMURA:
		idx = POSTPQ_DEMURA;
		break;
	case DPU_CRTC_POSTPQ_DEBURNIN_EN:
	case DPU_CRTC_POSTPQ_DEBURNIN:
		idx = POSTPQ_DEBURN_IN;
		break;
	case DPU_CRTC_POSTPQ_SPR_EN:
	case DPU_CRTC_POSTPQ_SPR:
		idx = POSTPQ_SPR;
		break;
	case DPU_CRTC_POSTPQ_CM_EN:
	case DPU_CRTC_POSTPQ_CM:
		idx = POSTPQ_CM;
		break;
	case DPU_CRTC_POSTPQ_LM_EN:
	case DPU_CRTC_POSTPQ_LM:
		idx = POSTPQ_LM;
		break;
	case DPU_CRTC_POSTPQ_GCE_EN:
	case DPU_CRTC_POSTPQ_GCE:
		idx = POSTPQ_GCE;
		break;
	case DPU_CRTC_POSTPQ_LPUS_EN:
	case DPU_CRTC_POSTPQ_LPUS:
		idx = POSTPQ_LPUS;
		break;
	case DPU_CRTC_POSTPQ_INSPECT_EN:
	case DPU_CRTC_POSTPQ_INSPECT:
		idx = POSTPQ_INSPECT;
		break;
	default:
		break;
	}

	return idx;
}

int dpu_color_postpq_event_init(struct drm_crtc *crtc, void *event)
{
	struct dpu_crtc_event *color_event = event;

	if (!crtc || !color_event)
		return -EINVAL;
	switch (color_event->event_type) {
	case DRM_PRIVATE_EVENT_POST_HISTOGRAM:
		/* INTR_ONLINE0_P1H1_HIST_DONE_INT */
		strscpy(color_event->event_irq_name, "p1h1_hist_done_int", sizeof(color_event->event_irq_name));
		color_event->enable = color_postpq_hist_event_enable;
		color_event->cb = color_postpq_hist_event_cb;
		break;
	case DRM_PRIVATE_EVENT_POST_LPUS:
		DPU_DEBUG("DRM_PRIVATE_EVENT_POST_LPUS postpq0");
		/* INTR_ONLINE0_P1H1_LPUS_DONE_INT */
		strscpy(color_event->event_irq_name, "p1h1_lpus_done_int", sizeof(color_event->event_irq_name));
		color_event->enable = color_postpq_lpus_event_enable;
		color_event->cb = color_postpq_lpus_event_cb;
		break;
	case DRM_PRIVATE_EVENT_POST_LPUS_V1:
		DPU_DEBUG("DRM_PRIVATE_EVENT_POST_LPUS_V1 postpq1");
		/* INTR_ONLINE0_P3_LPUS_DONE_INT */
		strscpy(color_event->event_irq_name, "p3_lpus_done_int", sizeof(color_event->event_irq_name));
		color_event->enable = color_postpq_lpus_event_enable;
		color_event->cb = color_postpq_lpus_event_cb_v1;
		break;
	case DRM_PRIVATE_EVENT_POST_LM_HISTOGRAM:
		/* if read debug value, shoule use INTR_ONLINE0_P1H1_LM_DONE_INT */
		strscpy(color_event->event_irq_name, "eof", sizeof(color_event->event_irq_name));
		color_event->enable = color_postpq_lm_event_enable;
		color_event->cb = color_postpq_lm_event_cb;
		break;
	case DRM_PRIVATE_EVENT_POST_GCE_HISTOGRAM:
		DPU_DEBUG("DRM_PRIVATE_EVENT_POST_GCE_HISTOGRAM postpq0");
		/* INTR_ONLINE0_P1H1_GCE_DONE_INT */
		strscpy(color_event->event_irq_name, "p1h1_gce_done_int", sizeof(color_event->event_irq_name));
		color_event->enable = color_postpq_gce_event_enable;
		color_event->cb = color_postpq_gce_event_cb;
		break;
	case DRM_PRIVATE_EVENT_POST_GCE_HISTOGRAM_V1:
		DPU_DEBUG("DRM_PRIVATE_EVENT_POST_GCE_HISTOGRAM_V1 postpq1");
		/* INTR_ONLINE0_P3_POSTPIPE1_GCE_DONE_INT */
		strscpy(color_event->event_irq_name, "p3_postpipe1_gce_done_int", sizeof(color_event->event_irq_name));
		color_event->enable = color_postpq_gce_event_enable;
		color_event->cb = color_postpq_gce_event_cb_v1;
		break;
	case DRM_PRIVATE_EVENT_POST_INSPECT:
		strscpy(color_event->event_irq_name, "eof", sizeof(color_event->event_irq_name));
		color_event->enable = color_postpq_inspect_event_enable;
		color_event->cb = color_postpq_inspect_event_cb;
		break;
	case DRM_PRIVATE_EVENT_DEBURNIN_TIMEOUT:
		DPU_DEBUG("DRM_PRIVATE_EVENT_DEBURNIN_TIMEOUT postpq0");
		strscpy(color_event->event_irq_name, "p1h1_postpipe_dbg_irq", sizeof(color_event->event_irq_name));
		color_event->enable = postpipe_irq_event_enable;
		color_event->cb = postpipe_irq_event_cb;
		break;
	default:
		DPU_DEBUG("unsupported color event type 0x%x\n", color_event->event_type);
		return -ENOENT;
	}

	return 0;
}

void dpu_color_postpq_blob_init(struct drm_crtc *crtc, struct color_postpq *postpq)
{
	postpq->hist_event.enable = 0;
	postpq->hist_event.hist_blob = drm_property_create_blob(crtc->dev,
			sizeof(struct dpu_hist_data), NULL);
	if (IS_ERR(postpq->hist_event.hist_blob))
		postpq->hist_event.hist_blob = NULL;

	postpq->lpus_event.enable = 0;
	postpq->lpus_event.blob = drm_property_create_blob(crtc->dev,
			sizeof(struct dpu_lpus_data), NULL);
	if (IS_ERR(postpq->lpus_event.blob))
		postpq->lpus_event.blob = NULL;

	postpq->lm_event.enable = 0;
	postpq->lm_event.blob = drm_property_create_blob(crtc->dev,
			sizeof(struct dpu_lm_data), NULL);
	if (IS_ERR(postpq->lm_event.blob))
		postpq->lm_event.blob = NULL;

	postpq->gce_event.enable = 0;
	postpq->gce_event.blob = drm_property_create_blob(crtc->dev,
			sizeof(struct dpu_gce_data), NULL);
	if (IS_ERR(postpq->gce_event.blob))
		postpq->gce_event.blob = NULL;

	postpq->insp_event.enable = 0;
	postpq->insp_event.blob = drm_property_create_blob(crtc->dev,
			sizeof(struct dpu_inspect_data), NULL);
	if (IS_ERR(postpq->insp_event.blob))
		postpq->insp_event.blob = NULL;

	postpq->postpipe_irq_event.enable = 0;
	postpq->postpipe_irq_event.blob = drm_property_create_blob(crtc->dev,
			sizeof(uint32_t), NULL);
	if (IS_ERR(postpq->postpipe_irq_event.blob))
		postpq->postpipe_irq_event.blob = NULL;

	postpq->lut3d_tag.pong = false;
	postpq->lut3d_tag.use_cpu = false;
	postpq->usrgma_tag.pong = false;
}

void dpu_res_helper_postpq_resource_release(struct dpu_res_mgr_ctx *ctx,
		struct dpu_crtc *dpu_crtc)
{
	if (!dpu_crtc->postpq)
		return;

	if (dpu_crtc->postpq->hw_gamma) {
		dpu_res_mgr_block_release(ctx,
				&dpu_crtc->postpq->hw_gamma->hw);
		dpu_crtc->postpq->hw_gamma = NULL;
	}

	if (dpu_crtc->postpq->hw_3dlut) {
		dpu_res_mgr_block_release(ctx,
				&dpu_crtc->postpq->hw_3dlut->hw);
		dpu_crtc->postpq->hw_3dlut = NULL;
	}

	if (dpu_crtc->postpq->hw_pq_top) {
		dpu_res_mgr_block_release(ctx,
				&dpu_crtc->postpq->hw_pq_top->hw);
		dpu_crtc->postpq->hw_pq_top = NULL;
	}

	if (dpu_crtc->postpq->hw_pre_proc) {
		dpu_res_mgr_block_release(ctx,
				&dpu_crtc->postpq->hw_pre_proc->hw);
		dpu_crtc->postpq->hw_pre_proc = NULL;
	}

	if (dpu_crtc->postpq->hw_hist) {
		dpu_res_mgr_block_release(ctx,
				&dpu_crtc->postpq->hw_hist->hw);
		dpu_crtc->postpq->hw_hist = NULL;
	}

	if (dpu_crtc->postpq->hw_scaler) {
		dpu_res_mgr_block_release(ctx,
				&dpu_crtc->postpq->hw_scaler->hw);
		dpu_crtc->postpq->hw_scaler = NULL;
	}

	if (dpu_crtc->postpq->hw_color_matrix) {
		dpu_res_mgr_block_release(ctx,
				&dpu_crtc->postpq->hw_color_matrix->hw);
		dpu_crtc->postpq->hw_color_matrix = NULL;
	}

	if (dpu_crtc->postpq->hw_gce) {
		dpu_res_mgr_block_release(ctx,
				&dpu_crtc->postpq->hw_gce->hw);
		dpu_crtc->postpq->hw_gce = NULL;
	}

	if (dpu_crtc->postpq->hw_lm) {
		dpu_res_mgr_block_release(ctx,
				&dpu_crtc->postpq->hw_lm->hw);
		dpu_crtc->postpq->hw_lm = NULL;
	}

	if (dpu_crtc->postpq->hw_cm) {
		dpu_res_mgr_block_release(ctx,
				&dpu_crtc->postpq->hw_cm->hw);
		dpu_crtc->postpq->hw_cm = NULL;
	}

	if (dpu_crtc->postpq->hw_de) {
		dpu_res_mgr_block_release(ctx,
				&dpu_crtc->postpq->hw_de->hw);
		dpu_crtc->postpq->hw_de = NULL;
	}

	if (dpu_crtc->postpq->hw_lpus) {
		dpu_res_mgr_block_release(ctx,
				&dpu_crtc->postpq->hw_lpus->hw);
		dpu_crtc->postpq->hw_lpus = NULL;
	}

	if (dpu_crtc->postpq->hw_spr) {
		dpu_res_mgr_block_release(ctx,
				&dpu_crtc->postpq->hw_spr->hw);
		dpu_crtc->postpq->hw_spr = NULL;
	}

	if (dpu_crtc->postpq->hw_demura) {
		dpu_res_mgr_block_release(ctx,
				&dpu_crtc->postpq->hw_demura->hw);
		dpu_crtc->postpq->hw_demura = NULL;
	}

	if (dpu_crtc->postpq->hw_demura_dcmp) {
		dpu_res_mgr_block_release(ctx,
				&dpu_crtc->postpq->hw_demura_dcmp->hw);
		dpu_crtc->postpq->hw_demura_dcmp = NULL;
	}

	if (dpu_crtc->postpq->hw_deburnin) {
		dpu_res_mgr_block_release(ctx,
				&dpu_crtc->postpq->hw_deburnin->hw);
		dpu_crtc->postpq->hw_deburnin = NULL;
	}

	if (dpu_crtc->postpq->hw_deburn_in_dcmp) {
		dpu_res_mgr_block_release(ctx,
				&dpu_crtc->postpq->hw_deburn_in_dcmp->hw);
		dpu_crtc->postpq->hw_deburn_in_dcmp = NULL;
	}
}

void dpu_res_helper_postpq_resource_reserve(struct dpu_res_mgr_ctx *ctx,
		struct dpu_crtc *dpu_crtc, u32 index, int blk_id)
{
	struct dpu_hw_blk *hw_blk;
	struct dpu_post_color_blks blks;

	if (!dpu_crtc->postpq)
		return;

	ctx->platform_ops->get_postpq_blk_id(blk_id, &blks);

	if (blks.postpipe_id >= 0) {
		hw_blk = dpu_res_mgr_block_reserve_id(ctx, index, BLK_POST_PIPE_TOP,
				blks.postpipe_id, false);
		if (IS_ERR_OR_NULL(hw_blk)) {
			DPU_ERROR("failed to reserve post pipe top %d\n", blks.postpipe_id);
			return;
		}
		dpu_crtc->hw_post_pipe_top = to_dpu_hw_post_pipe_top(hw_blk);
	} else {
		dpu_crtc->hw_post_pipe_top = NULL;
	}

	if (blks.postpqtop_id >= 0) {
		hw_blk = dpu_res_mgr_block_reserve_id(ctx,
				index, BLK_POST_PQ_TOP, blks.postpqtop_id, false);
		if (IS_ERR_OR_NULL(hw_blk)) {
			DPU_ERROR("failed to reserve post pq top %d\n", blks.postpqtop_id);
			return;
		}

		dpu_crtc->postpq->hw_pq_top = to_dpu_hw_postpq_top(hw_blk);
	} else {
		dpu_crtc->postpq->hw_pq_top = NULL;
	}

	if (blks.postpreproc_id >= 0) {
		hw_blk = dpu_res_mgr_block_reserve_id(ctx,
				index, BLK_POST_PRE_PROC, blks.postpreproc_id, false);
		if (IS_ERR_OR_NULL(hw_blk)) {
			DPU_ERROR("failed to reserve post preproc %d\n", blks.postpreproc_id);
			return;
		}

		dpu_crtc->postpq->hw_pre_proc = to_dpu_hw_postpre_proc(hw_blk);
	} else {
		dpu_crtc->postpq->hw_pre_proc = NULL;
	}

	if (blks.usergamma_id >= 0) {
		hw_blk = dpu_res_mgr_block_reserve_id(ctx,
				index, BLK_POST_GAMMA, blks.usergamma_id, false);
		if (IS_ERR_OR_NULL(hw_blk)) {
			DPU_ERROR("failed to reserve post gamma %d\n", blks.usergamma_id);
			return;
		}

		dpu_crtc->postpq->hw_gamma = to_dpu_hw_post_gamma(hw_blk);
	} else {
		dpu_crtc->postpq->hw_gamma = NULL;
	}

	if (blks.lut3d_id >= 0) {
		hw_blk = dpu_res_mgr_block_reserve_id(ctx,
				index, BLK_POST_3DLUT, blks.lut3d_id, false);
		if (IS_ERR_OR_NULL(hw_blk)) {
			DPU_ERROR("failed to reserve post 3dlut %d\n", blks.lut3d_id);
			return;
		}

		dpu_crtc->postpq->hw_3dlut = to_dpu_hw_post_3dlut(hw_blk);
	} else {
		dpu_crtc->postpq->hw_3dlut = NULL;
	}

	if (blks.hist_id >= 0) {
		hw_blk = dpu_res_mgr_block_reserve_id(ctx,
				index, BLK_POST_HIST, blks.hist_id, false);
		if (IS_ERR_OR_NULL(hw_blk)) {
			DPU_ERROR("failed to reserve post histogram %d\n", blks.hist_id);
			return;
		}
		dpu_crtc->postpq->hw_hist =	to_dpu_hw_post_hist(hw_blk);
	} else {
		dpu_crtc->postpq->hw_hist = NULL;
	}

	if (blks.scale_id >= 0) {
		hw_blk = dpu_res_mgr_block_reserve_id(ctx,
				index, BLK_POST_SCALER, blks.scale_id, false);
		if (IS_ERR_OR_NULL(hw_blk)) {
			DPU_ERROR("failed to reserve post scaler %d\n", blks.scale_id);
			return;
		}
		dpu_crtc->postpq->hw_scaler = to_dpu_hw_post_scaler(hw_blk);
	} else {
		dpu_crtc->postpq->hw_scaler = NULL;
	}

	if (blks.colormatrix_id >= 0) {
		hw_blk = dpu_res_mgr_block_reserve_id(ctx,
				index, BLK_POST_COLOR_MATRIX, blks.colormatrix_id, false);
		if (IS_ERR_OR_NULL(hw_blk)) {
			DPU_ERROR("failed to reserve post colormatrix %d\n", blks.colormatrix_id);
			return;
		}
		dpu_crtc->postpq->hw_color_matrix =	to_dpu_hw_post_color_matrix(hw_blk);
	} else {
		dpu_crtc->postpq->hw_color_matrix = NULL;
	}

	if (blks.gce_id >= 0) {
		hw_blk = dpu_res_mgr_block_reserve_id(ctx,
				index, BLK_POST_GCE, blks.gce_id, false);
		if (IS_ERR_OR_NULL(hw_blk)) {
			DPU_ERROR("failed to reserve post gce %d\n", blks.gce_id);
			return;
		}
		dpu_crtc->postpq->hw_gce = to_dpu_hw_post_gce(hw_blk);
	} else {
		dpu_crtc->postpq->hw_gce = NULL;
	}

	if (blks.lm_id >= 0) {
		hw_blk = dpu_res_mgr_block_reserve_id(ctx,
				index, BLK_POST_LM, blks.lm_id, false);
		if (IS_ERR_OR_NULL(hw_blk)) {
			DPU_ERROR("failed to reserve post lm %d\n", blks.lm_id);
			return;
		}
		dpu_crtc->postpq->hw_lm = to_dpu_hw_post_lm(hw_blk);
	} else {
		dpu_crtc->postpq->hw_lm = NULL;
	}

	if (blks.cm_id >= 0) {
		hw_blk = dpu_res_mgr_block_reserve_id(ctx,
				index, BLK_POST_CM, blks.cm_id, false);
		if (IS_ERR_OR_NULL(hw_blk)) {
			DPU_ERROR("failed to reserve post cm %d\n", blks.cm_id);
			return;
		}
		dpu_crtc->postpq->hw_cm = to_dpu_hw_post_cm(hw_blk);
	} else {
		dpu_crtc->postpq->hw_cm = NULL;
	}

	if (blks.de_id >= 0) {
		hw_blk = dpu_res_mgr_block_reserve_id(ctx,
				index, BLK_POST_DE, blks.de_id, false);
		if (IS_ERR_OR_NULL(hw_blk)) {
			DPU_ERROR("failed to reserve post de %d\n", blks.de_id);
			return;
		}
		dpu_crtc->postpq->hw_de = to_dpu_hw_post_de(hw_blk);
	} else {
		dpu_crtc->postpq->hw_de = NULL;
	}

	if (blks.lpus_id >= 0) {
		hw_blk = dpu_res_mgr_block_reserve_id(ctx,
				index, BLK_POST_LPUS, blks.lpus_id, false);
		if (IS_ERR_OR_NULL(hw_blk)) {
			DPU_ERROR("failed to reserve post lpus %d\n", blks.lpus_id);
			return;
		}
		dpu_crtc->postpq->hw_lpus = to_dpu_hw_post_lpus(hw_blk);
	} else {
		dpu_crtc->postpq->hw_lpus = NULL;
	}

	if (blks.spr_id >= 0) {
		hw_blk = dpu_res_mgr_block_reserve_id(ctx,
				index, BLK_POST_SPR, blks.spr_id, false);
		if (IS_ERR_OR_NULL(hw_blk)) {
			DPU_ERROR("failed to reserve post spr %d\n", blks.spr_id);
			return;
		}
		dpu_crtc->postpq->hw_spr = to_dpu_hw_post_spr(hw_blk);
	} else {
		dpu_crtc->postpq->hw_spr = NULL;
	}

	if (blks.demura_id >= 0) {
		hw_blk = dpu_res_mgr_block_reserve_id(ctx,
				index, BLK_POST_DEMURA, blks.demura_id, false);
		if (IS_ERR_OR_NULL(hw_blk)) {
			DPU_ERROR("failed to reserve post demura %d\n", blks.demura_id);
			return;
		}
		dpu_crtc->postpq->hw_demura = to_dpu_hw_post_demura(hw_blk);
	} else {
		dpu_crtc->postpq->hw_demura = NULL;
	}

	if (blks.demura_dcmp_id >= 0) {
		hw_blk = dpu_res_mgr_block_reserve_id(ctx,
				index, BLK_POST_DEMURA_DCMP, blks.demura_dcmp_id, false);
		if (IS_ERR_OR_NULL(hw_blk)) {
			DPU_ERROR("failed to reserve post demura dcmp %d\n", blks.demura_dcmp_id);
			return;
		}
		dpu_crtc->postpq->hw_demura_dcmp = to_dpu_hw_post_demura_dcmp(hw_blk);
	} else {
		dpu_crtc->postpq->hw_demura_dcmp = NULL;
	}

	if (blks.deburnin_id >= 0) {
		hw_blk = dpu_res_mgr_block_reserve_id(ctx,
				index, BLK_POST_DEBURIN, blks.deburnin_id, false);
		if (IS_ERR_OR_NULL(hw_blk)) {
			DPU_ERROR("failed to reserve post deburnin %d\n", blks.deburnin_id);
			return;
		}
		dpu_crtc->postpq->hw_deburnin = to_dpu_hw_post_deburnin(hw_blk);
	} else {
		dpu_crtc->postpq->hw_deburnin = NULL;
	}

	if (blks.deburnin_dcmp_id >= 0) {
		hw_blk = dpu_res_mgr_block_reserve_id(ctx,
				index, BLK_POST_DEBURIN_DCMP, blks.deburnin_dcmp_id, false);
		if (IS_ERR_OR_NULL(hw_blk)) {
			DPU_ERROR("failed to reserve post deburnin dcmp %d\n", blks.deburnin_dcmp_id);
			return;
		}
		dpu_crtc->postpq->hw_deburn_in_dcmp = to_dpu_hw_post_deburnin_dcmp(hw_blk);
	} else {
		dpu_crtc->postpq->hw_deburn_in_dcmp = NULL;
	}
}

void dpu_hw_postpq_blks_prepare(struct color_postpq *pq, s64 *node_id)
{
	if (!pq)
		return;

	if (pq->hw_gamma)
		pq->hw_gamma->hw.cmd_node = node_id;
	if (pq->hw_3dlut)
		pq->hw_3dlut->hw.cmd_node = node_id;
	if (pq->hw_pq_top)
		pq->hw_pq_top->hw.cmd_node = node_id;
	if (pq->hw_pre_proc)
		pq->hw_pre_proc->hw.cmd_node = node_id;
	if (pq->hw_hist)
		pq->hw_hist->hw.cmd_node = node_id;
	if (pq->hw_scaler)
		pq->hw_scaler->hw.cmd_node = node_id;
	if (pq->hw_color_matrix)
		pq->hw_color_matrix->hw.cmd_node = node_id;
	if (pq->hw_demura)
		pq->hw_demura->hw.cmd_node = node_id;
	if (pq->hw_demura_dcmp)
		pq->hw_demura_dcmp->hw.cmd_node = node_id;
	if (pq->hw_deburnin)
		pq->hw_deburnin->hw.cmd_node = node_id;
	if (pq->hw_deburn_in_dcmp)
		pq->hw_deburn_in_dcmp->hw.cmd_node = node_id;
	if (pq->hw_spr)
		pq->hw_spr->hw.cmd_node = node_id;
	if (pq->hw_de)
		pq->hw_de->hw.cmd_node = node_id;
	if (pq->hw_cm)
		pq->hw_cm->hw.cmd_node = node_id;
	if (pq->hw_lm)
		pq->hw_lm->hw.cmd_node = node_id;
	if (pq->hw_gce)
		pq->hw_gce->hw.cmd_node = node_id;
	if (pq->hw_lpus)
		pq->hw_lpus->hw.cmd_node = node_id;
}

void *to_dpu_hw_post_feature(u32 feature, struct color_postpq *postpq)
{
	switch (feature) {
	case HW_POST_GAMMA:
		return postpq->hw_gamma;
	case HW_POST_3DLUT:
		return postpq->hw_3dlut;
	case HW_POST_PQ_TOP:
		return postpq->hw_pq_top;
	case HW_POST_PRE_PROC:
		return postpq->hw_pre_proc;
	case HW_POST_HIST:
		return postpq->hw_hist;
	case HW_POST_SCALER:
		return postpq->hw_scaler;
	case HW_POST_COLOR_MATRIX:
		return postpq->hw_color_matrix;
	case HW_POST_GCE:
		return postpq->hw_gce;
	case HW_POST_LM:
		return postpq->hw_lm;
	case HW_POST_CM:
		return postpq->hw_cm;
	case HW_POST_DE:
		return postpq->hw_de;
	case HW_POST_LPUS:
		return postpq->hw_lpus;
	case HW_POST_SPR:
		return postpq->hw_spr;
	case HW_POST_DEMURA:
		return postpq->hw_demura;
	case HW_POST_DEMURA_DCMP:
		return postpq->hw_demura_dcmp;
	case HW_POST_DEBURNIN:
		return postpq->hw_deburnin;
	case HW_POST_DEBURNIN_DCMP:
		return postpq->hw_deburn_in_dcmp;
	default:
		break;
	}
	return NULL;
}

void *to_dpu_post_pq_event(u32 feature, struct color_postpq *postpq)
{
	if (!postpq)
		return NULL;
	switch (feature) {
	case HW_POST_HIST:
		return &postpq->hist_event;
	case HW_POST_GCE:
		return &postpq->gce_event;
	case HW_POST_LM:
		return &postpq->lm_event;
	case HW_POST_LPUS:
		return &postpq->lpus_event;
	case HW_POST_INSPECT:
		return &postpq->insp_event;
	case HW_POST_PQ_TOP:
		return &postpq->postpipe_irq_event;
	default:
		break;
	}
	return NULL;
}

void dpu_color_postpq_status_dump(struct drm_crtc *crtc)
{
	struct color_postpq *postpq = color_postpq_get(crtc);

	if (!postpq) {
		DPU_ERROR("invalid postpq %pK\n", postpq);
		return;
	}

	postpq_inspect_status_dump(crtc);
	postpq_cm_status_dump(postpq);
	postpq_de_status_dump(postpq);
	postpq_deburn_in_status_dump(postpq);
	postpq_demura_status_dump(postpq);
	postpq_gce_status_dump(postpq);
	postpq_hist_status_dump(postpq);
	postpq_lm_status_dump(postpq);
	postpq_lpus_status_dump(postpq);
	postpq_scaler_status_dump(postpq);
	postpq_spr_status_dump(postpq);
}

bool dpu_color_postpq_need_restore_partition(struct drm_crtc *crtc)
{
	struct dpu_crtc *dpu_crtc = NULL;
	uint32_t restore_mask;
	int mixer_id;

	if (!crtc) {
		DPU_ERROR("invalid crtc %pK\n", crtc);
		return NULL;
	}

	dpu_crtc = to_dpu_crtc(crtc);
	mixer_id = dpu_crtc->hw_mixer->hw.blk_id;

	switch (mixer_id) {
	case MIXER_HW_0:
		restore_mask = IDLE_RESTART_P1;
		break;
	case MIXER_HW_1:
		restore_mask = IDLE_RESTART_P3;
		break;
	default:
		restore_mask = IDLE_NO_NEED_RESTORE;
	}

	return need_restore_after_idle(crtc, restore_mask);
}


bool dpu_color_postpq_need_skip_commit_feature(struct drm_crtc *crtc, uint32_t feature)
{
	struct dpu_crtc *dpu_crtc;
	struct color_postpq *postpq;
	struct dpu_hw_mixer *hw_mixer;
	struct postpq_property_node *prop_node;
	int mixer_id;

	if (!crtc) {
		DPU_ERROR("invalid crtc %pK\n", crtc);
		return false;
	}

	postpq = color_postpq_get(crtc);
	if (!postpq)
		return false;

	dpu_crtc = to_dpu_crtc(crtc);
	hw_mixer = dpu_crtc->hw_mixer;
	if (!hw_mixer) {
		DPU_ERROR("hw_mixer is NULL\n");
		return false;
	}

	mixer_id = hw_mixer->hw.blk_id;
	/* F3 mixer1 doesn't support sram data retention, need commit feature */
	if (mixer_id == MIXER_HW_1)
		return false;

	if (!need_restore_after_idle(crtc, IDLE_RESTORE_P0)) {
		if (feature == DPU_CRTC_POSTPQ_3DLUT) {
			list_for_each_entry(prop_node, &postpq->dirty_list, dirty_head) {
				if (prop_node->feature == DPU_CRTC_POSTPQ_3DLUT)
					return false;
			}
			return true;
		}
	}
	return false;
}

bool dpu_color_postpq_need_skip_flush_feature(struct drm_crtc *crtc, int module_idx)
{
	struct dpu_crtc *dpu_crtc;
	struct color_postpq *postpq;
	struct dpu_hw_mixer *hw_mixer;
	struct postpq_property_node *prop_node;
	int mixer_id;

	if (!crtc) {
		DPU_ERROR("invalid crtc %pK\n", crtc);
		return false;
	}

	postpq = color_postpq_get(crtc);
	if (!postpq)
		return false;

	dpu_crtc = to_dpu_crtc(crtc);
	hw_mixer = dpu_crtc->hw_mixer;
	if (!hw_mixer) {
		DPU_ERROR("hw_mixer is NULL\n");
		return false;
	}

	mixer_id = hw_mixer->hw.blk_id;
	/* F3 mixer1 doesn't support sram data retention, need flush feature */
	if (mixer_id == MIXER_HW_1)
		return false;

	if (!need_restore_after_idle(crtc, IDLE_RESTORE_P0)) {
		if (module_idx == POSTPQ_DPP_3DLUT) {
			list_for_each_entry(prop_node, &postpq->dirty_list, dirty_head) {
				if (to_postpq_module_idx(prop_node->feature) == POSTPQ_DPP_3DLUT)
					return false;
			}

			if (postpq->lut3d_tag.pong)
				postpq->lut3d_tag.use_cpu = true;
			else
				return true;
		}
	}

	return false;
}

void dpu_color_postpq_hw_cfg_size_set(struct drm_crtc_state *state)
{
	struct dpu_crtc_state *cstate;
	struct dpu_crtc *dpu_crtc;
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;
	struct postpq_hw_cfg cfg;
	int mixer_id;

	dpu_crtc = to_dpu_crtc(state->crtc);
	cstate = to_dpu_crtc_state(state);

	memset(&cfg, 0, sizeof(cfg));
	cfg.lm_width = dpu_get_pipe_width(dpu_crtc, cstate);
	cfg.lm_height = cstate->lm_height;

	/* mixer0 supports scaler, input(mixer) and output(panel) size can differ.
	 * other mixers do not support scaler, input and output must be identical.
	 */
	mixer_id = dpu_crtc->hw_mixer->hw.blk_id;
	if (mixer_id != MIXER_HW_0) {
		cfg.panel_width = cfg.lm_width;
		cfg.panel_height = cfg.lm_height;
	} else {
		cfg.panel_width = dpu_crtc->source_split_en ? (state->mode.hdisplay / 2) : state->mode.hdisplay;
		cfg.panel_height = cstate->pu_cfg.height;
	}

	/* write postpipe top scaler output size registers every frame */
	hw_post_pipe_top = dpu_crtc->hw_post_pipe_top;
	if (hw_post_pipe_top)
		hw_post_pipe_top->ops.scaler_output_size_set(&hw_post_pipe_top->hw, &cfg);

	DPU_DEBUG("set mixer[%d] post pipe size, input(WxH):(%dx%d), output(%dx%d)\n",
			mixer_id, cfg.lm_width, cfg.lm_height,
			cfg.panel_width, cfg.panel_height);
}
