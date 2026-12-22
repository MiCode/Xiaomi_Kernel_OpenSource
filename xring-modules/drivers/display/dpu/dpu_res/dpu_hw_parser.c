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
/* Copyright (c) 2015-2018, The Linux Foundation. All rights reserved. */

#include "dpu_log.h"
#include "dpu_dt_util.h"
#include "dpu_hw_parser.h"

struct dpu_blk_type_str {
	enum dpu_blk_type type;
	char *type_str;
};

/* block type string for converting enum to string */
static struct dpu_blk_type_str blk_type_str[] = {
	{BLK_NONE, "blk_no_defined"},
	{BLK_DPU_TOP, "blk_dpu_top"},
	{BLK_CTL_TOP, "blk_ctl_top"},
	{BLK_SCENE_CTL, "blk_scene_ctl"},
	{BLK_DFX, "blk_dfx_ctl"},
	{BLK_RCH_TOP, "blk_rch_top"},
	{BLK_RCH, "blk_rch"},
	{BLK_PREPIPE_TOP, "blk_prepipe_top"},
	{BLK_PRE_SCALER, "blk_pre_scaler"},
	{BLK_TM, "blk_pre_tm"},
	{BLK_PRE_3DLUT, "blk_pre_3dlut"},
	{BLK_PRE_HIST, "blk_pre_hist"},
	{BLK_PRE_SCALER_1D, "blk_pre_scaler_1d"},
	{BLK_PRE_LTM, "blk_pre_ltm"},
	{BLK_PRE_CMLITE, "blk_pre_cmlite"},
	{BLK_PRE_DE, "blk_pre_de"},
	{BLK_PRE_HWBLUR, "blk_pre_hwblur"},
	{BLK_MIXER, "blk_mixer"},
	{BLK_POST_PIPE_TOP, "blk_post_pipe_top"},
	{BLK_POST_PQ_TOP, "blk_post_pq_top"},
	{BLK_POST_PRE_PROC, "blk_post_pre_proc"},
	{BLK_ACAD, "blk_acad"},
	{BLK_POST_3DLUT, "blk_post_3dlut"},
	{BLK_POST_GAMMA, "blk_post_gamma"},
	{BLK_POST_HIST, "blk_post_hist"},
	{BLK_POST_SCALER, "blk_post_scaler"},
	{BLK_POST_GCE, "blk_post_gce"},
	{BLK_POST_LM, "blk_post_lm"},
	{BLK_POST_CM, "blk_post_cm"},
	{BLK_POST_LPUS, "blk_post_lpus"},
	{BLK_POST_COLOR_MATRIX, "blk_post_color_matrix"},
	{BLK_POST_DE, "blk_post_de"},
	{BLK_POST_SPR, "blk_post_spr"},
	{BLK_POST_DEMURA, "blk_post_demura"},
	{BLK_POST_DEMURA_DCMP, "blk_post_demura_dcmp"},
	{BLK_POST_DEBURIN, "blk_post_deburnin"},
	{BLK_POST_DEBURIN_DCMP, "blk_post_deburnin_dcmp"},
	{BLK_DSC, "blk_dsc"},
	{BLK_DSC_WDMA, "blk_dsc_wdma"},
	{BLK_DSC_RDMA, "blk_dsc_rdma"},
	{BLK_DSC_RDMA_TOP, "blk_dsc_rdma_top"},
	{BLK_WB_TOP, "blk_wb_top"},
	{BLK_WB, "blk_wb"},
	{BLK_OUTCTRL_PRE_CMPS, "blk_outctrl_pre_cmps"},
	{BLK_OUTCTRL_PRE_CMPS_SPECIAL, "blk_outctrl_pre_cmps_special"},
	{BLK_WB_SCALER, "blk_wb_scaler"},
	{BLK_DPU_INTR, "blk_dpu_intr"},
	{BLK_LPCTRL, "blk_lpctrl"},
	{BLK_DPU_GLB, "blk_dpu_glb"},
};

enum {
	REG_OFFSET,
	REG_LEN,
	REG_PROP_MAX,
};

/* the device tree node group definition of dpu top block */
static struct prop_node dpu_common_nodes[] = {
	{REG_OFFSET, "common-offset", true, PROP_TYPE_U32_ARRAY},
	{REG_LEN, "common-len", true, PROP_TYPE_U32_ARRAY},
};

enum {
	RCH_OFFSET,
	RCH_LEN,
	RCH_TYPE,
	RCH_PROP_MAX
};

/* the device tree node group definition of r-channel block */
static struct prop_node rch_nodes[] = {
	{RCH_OFFSET, "rch-offset", true, PROP_TYPE_U32_ARRAY},
	{RCH_LEN, "rch-len", true, PROP_TYPE_U32_ARRAY},
	/* rch-type: rch, rch_v_lite, rch_g */
	{RCH_TYPE, "rch-type", true, PROP_TYPE_STRING_ARRAY},
};

enum {
	PREPIPE_TOP_OFFSET,
	PREPIPE_TOP_LEN,
	PREPIPE_TOP_TYPE,
	PREPIPE_TOP_BOUND_RCH,
	PREPIPE_TOP_PROP_MAX
};

/* the device tree node group definition of prepipe top block */
static struct prop_node prepipe_top_nodes[] = {
	{PREPIPE_TOP_OFFSET, "prepipe-top-offset", true, PROP_TYPE_U32_ARRAY},
	{PREPIPE_TOP_LEN, "prepipe-top-len", true, PROP_TYPE_U32_ARRAY},
	/* prepipe-top-type: prepipe_top_lite, prepipe_top_full */
	{PREPIPE_TOP_TYPE, "prepipe-top-type", true, PROP_TYPE_STRING_ARRAY},
	{PREPIPE_TOP_BOUND_RCH, "prepipe-top-bound-rch", true, PROP_TYPE_U32_ARRAY},
};

enum {
	PRE_SCALER_OFFSET,
	PRE_SCALER_LEN,
	PRE_SCALER_BOUND_RCH,
	PRE_SCALER_PROP_MAX
};

/* the device tree node group definition of pre scaler block */
static struct prop_node pre_scaler_nodes[] = {
	{PRE_SCALER_OFFSET, "pre-scaler2d-offset", true, PROP_TYPE_U32_ARRAY},
	{PRE_SCALER_LEN, "pre-scaler2d-len", true, PROP_TYPE_U32_ARRAY},
	/* pre-scaler-bound-rch: rch_v_0 ~ 3 */
	{PRE_SCALER_BOUND_RCH, "pre-scaler2d-bound-rch", true, PROP_TYPE_U32_ARRAY},
};

enum {
	TM_OFFSET,
	TM_LEN,
	TM_TYPE,
	TM_BOUND_RCH,
	TM_PROP_MAX
};

/* the device tree node group definition of tone mapping block */
static struct prop_node tm_nodes[] = {
	{TM_OFFSET, "pre-tm-offset", true, PROP_TYPE_U32_ARRAY},
	{TM_LEN, "pre-tm-len", true, PROP_TYPE_U32_ARRAY},
	/* tm-type: tm, tm_lite */
	{TM_TYPE, "pre-tm-type", true, PROP_TYPE_STRING_ARRAY},
	{TM_BOUND_RCH, "pre-tm-bound-rch", true, PROP_TYPE_U32_ARRAY},
};

enum {
	PRE_LUT3D_OFFSET,
	PRE_LUT3D_LEN,
	PRE_LUT3D_BOUND_RCH,
	PRE_LUT3D_PROP_MAX
};

/* the device tree node group definition of pre_lut3d block */
static struct prop_node pre_lut3d_nodes[] = {
	{PRE_LUT3D_OFFSET, "pre-lut3d-offset", true, PROP_TYPE_U32_ARRAY},
	{PRE_LUT3D_LEN, "pre-lut3d-len", true, PROP_TYPE_U32_ARRAY},
	/* pre-lut3d-bound-rch: rch_v_0 */
	{PRE_LUT3D_BOUND_RCH, "pre-lut3d-bound-rch", true, PROP_TYPE_U32_ARRAY},
};

enum {
	PRE_HIST_OFFSET,
	PRE_HIST_LEN,
	PRE_HIST_BOUND_RCH,
	PRE_HIST_PROP_MAX
};

/* the device tree node group definition of pre_hist block */
static struct prop_node pre_hist_nodes[] = {
	{PRE_HIST_OFFSET, "pre-hist-offset", true, PROP_TYPE_U32_ARRAY},
	{PRE_HIST_LEN, "pre-hist-len", true, PROP_TYPE_U32_ARRAY},
	/* pre-hist-bound-rch: rch_v_0 */
	{PRE_HIST_BOUND_RCH, "pre-hist-bound-rch", true, PROP_TYPE_U32_ARRAY},
};

enum {
	PRE_CMLITE_OFFSET,
	PRE_CMLITE_LEN,
	PRE_CMLITE_BOUND_RCH,
	PRE_CMLITE_PROP_MAX
};

/* the device tree node group definition of pre_cmlite block */
static struct prop_node pre_cmlite_nodes[] = {
	{PRE_CMLITE_OFFSET, "pre-cmlite-offset", true, PROP_TYPE_U32_ARRAY},
	{PRE_CMLITE_LEN, "pre-cmlite-len", true, PROP_TYPE_U32_ARRAY},
	/* pre-cmlite-bound-rch: rch_v_0 */
	{PRE_CMLITE_BOUND_RCH, "pre-cmlite-bound-rch", true, PROP_TYPE_U32_ARRAY},
};

enum {
	PRE_LTM_OFFSET,
	PRE_LTM_LEN,
	PRE_LTM_BOUND_RCH,
	PRE_LTM_PROP_MAX
};

/* the device tree node group definition of pre_ltm block */
static struct prop_node pre_ltm_nodes[] = {
	{PRE_LTM_OFFSET, "pre-ltm-offset", true, PROP_TYPE_U32_ARRAY},
	{PRE_LTM_LEN, "pre-ltm-len", true, PROP_TYPE_U32_ARRAY},
	/* pre-ltm-bound-rch: rch_v_0 */
	{PRE_LTM_BOUND_RCH, "pre-ltm-bound-rch", true, PROP_TYPE_U32_ARRAY},
};

enum {
	PRE_DE_OFFSET,
	PRE_DE_LEN,
	PRE_DE_BOUND_RCH,
	PRE_DE_PROP_MAX
};

/* the device tree node group definition of pre_de block */
static struct prop_node pre_de_nodes[] = {
	{PRE_DE_OFFSET, "pre-de-offset", true, PROP_TYPE_U32_ARRAY},
	{PRE_DE_LEN, "pre-de-len", true, PROP_TYPE_U32_ARRAY},
	/* pre-de-bound-rch: rch_v_0 */
	{PRE_DE_BOUND_RCH, "pre-de-bound-rch", true, PROP_TYPE_U32_ARRAY},
};

enum {
	PRE_SCALER_1D_OFFSET,
	PRE_SCALER_1D_LEN,
	PRE_SCALER_1D_BOUND_RCH,
	PRE_SCALER_1D_PROP_MAX
};

/* the device tree node group definition of pre_scaler8x8 block */
static struct prop_node pre_scaler1d_nodes[] = {
	{PRE_SCALER_1D_OFFSET, "pre-scaler1d-offset", true, PROP_TYPE_U32_ARRAY},
	{PRE_SCALER_1D_LEN, "pre-scaler1d-len", true, PROP_TYPE_U32_ARRAY},
	/* pre-scaler8x8-bound-rch: rch_v_0 */
	{PRE_SCALER_1D_BOUND_RCH, "pre-scaler1d-bound-rch", true, PROP_TYPE_U32_ARRAY},
};

enum {
	PRE_HWBLUR_OFFSET,
	PRE_HWBLUR_LEN,
	PRE_HWBLUR_BOUND_RCH,
	PRE_HWBLUR_PROP_MAX
};

/* the device tree node group definition of pre_de block */
static struct prop_node pre_hwblur_nodes[] = {
	{PRE_HWBLUR_OFFSET, "pre-hwblur-offset", true, PROP_TYPE_U32_ARRAY},
	{PRE_HWBLUR_LEN, "pre-hwblur-len", true, PROP_TYPE_U32_ARRAY},
	/* pre-hwblur-bound-rch: rch_v_0 */
	{PRE_HWBLUR_BOUND_RCH, "pre-hwblur-bound-rch", true, PROP_TYPE_U32_ARRAY},
};

enum {
	MIXER_OFFSET,
	MIXER_LEN,
	MIXER_TYPE,
	MIXER_PROP_MAX
};

/* the device tree node group definition of mixer block */
static struct prop_node mixer_nodes[] = {
	{MIXER_OFFSET, "mixer-offset", true, PROP_TYPE_U32_ARRAY},
	{MIXER_LEN, "mixer-len", true, PROP_TYPE_U32_ARRAY},
	/* mixer-type: "primary", "secondary", "writeback" */
	{MIXER_TYPE, "mixer-type", true, PROP_TYPE_STRING_ARRAY},
};

enum {
	OUTCTRL_PRE_CMPS_OFFSET,
	OUTCTRL_PRE_CMPS_LEN,
	OUTCTRL_PRE_CMPS_TYPE,
	OUTCTRL_PRE_CMPS_PRO_MAX
};

/* the device tree node group definition of mixer block */
static struct prop_node outctrl_pre_cmps_nodes[] = {
	{OUTCTRL_PRE_CMPS_OFFSET, "outctrl-pre-comps-offset", true, PROP_TYPE_U32_ARRAY},
	{OUTCTRL_PRE_CMPS_LEN, "outctrl-pre-comps-len", true, PROP_TYPE_U32_ARRAY},
	{OUTCTRL_PRE_CMPS_TYPE, "outctrl-pre-comps-type", true, PROP_TYPE_U32_ARRAY},
};

enum {
	OUTCTRL_PRE_CMPS_SPECIAL_OFFSET,
	OUTCTRL_PRE_CMPS_SPECIAL_LEN,
	OUTCTRL_PRE_CMPS_SPECIAL_PRO_MAX
};

/* the device tree node group definition of mixer block */
struct prop_node outctrl_pre_cmps_special_nodes[] = {
	{OUTCTRL_PRE_CMPS_SPECIAL_OFFSET, "outctrl-pre-comps-special-offset", true, PROP_TYPE_U32_ARRAY},
	{OUTCTRL_PRE_CMPS_SPECIAL_LEN, "outctrl-pre-comps-special-len", true, PROP_TYPE_U32_ARRAY},
};

enum {
	LPCTRL_OFFSET,
	LPCTRL_LEN,
	LPCTRL_PROP_MAX
};

/* the device tree node group definition of lpctrl block */
struct prop_node lpctrl_nodes[] = {
	{LPCTRL_OFFSET, "lpctrl-offset", true, PROP_TYPE_U32_ARRAY},
	{LPCTRL_LEN, "lpctrl-len", true, PROP_TYPE_U32_ARRAY},
};

enum {
	POST_PIPE_TOP_OFFSET,
	POST_PIPE_TOP_LEN,
	POST_PIPE_TOP_BOUND_MIXER,
	POST_PIPE_TOP_PROP_MAX
};

static struct prop_node post_pipe_top_nodes[] = {
	{POST_PIPE_TOP_OFFSET, "post-pipe-top-offset", true, PROP_TYPE_U32_ARRAY},
	{POST_PIPE_TOP_LEN, "post-pipe-top-len", true, PROP_TYPE_U32_ARRAY},
	{POST_PIPE_TOP_BOUND_MIXER, "post-pipe-top-bound-mixer", true, PROP_TYPE_U32_ARRAY},
};

enum {
	POST_GCE_OFFSET,
	POST_GCE_LEN,
	POST_GCE_BOUND_MIXER,
	POST_GCE_PROP_MAX
};

static struct prop_node post_gce_nodes[] = {
	{POST_GCE_OFFSET, "post-gce-offset", true, PROP_TYPE_U32_ARRAY},
	{POST_GCE_LEN, "post-gce-len", true, PROP_TYPE_U32_ARRAY},
	{POST_GCE_BOUND_MIXER, "post-gce-bound-mixer", true, PROP_TYPE_U32_ARRAY},
};

enum {
	POST_LM_OFFSET,
	POST_LM_LEN,
	POST_LM_BOUND_MIXER,
	POST_LM_PROP_MAX
};

static struct prop_node post_lm_nodes[] = {
	{POST_LM_OFFSET, "post-lm-offset", true, PROP_TYPE_U32_ARRAY},
	{POST_LM_LEN, "post-lm-len", true, PROP_TYPE_U32_ARRAY},
	{POST_LM_BOUND_MIXER, "post-lm-bound-mixer", true, PROP_TYPE_U32_ARRAY},
};

enum {
	POST_CM_OFFSET,
	POST_CM_LEN,
	POST_CM_BOUND_MIXER,
	POST_CM_PROP_MAX
};

static struct prop_node post_cm_nodes[] = {
	{POST_CM_OFFSET, "post-cm-offset", true, PROP_TYPE_U32_ARRAY},
	{POST_CM_LEN, "post-cm-len", true, PROP_TYPE_U32_ARRAY},
	{POST_CM_BOUND_MIXER, "post-cm-bound-mixer", true, PROP_TYPE_U32_ARRAY},
};

enum {
	POST_DE_OFFSET,
	POST_DE_LEN,
	POST_DE_BOUND_MIXER,
	POST_DE_PROP_MAX
};

static struct prop_node post_de_nodes[] = {
	{POST_DE_OFFSET, "post-de-offset", true, PROP_TYPE_U32_ARRAY},
	{POST_DE_LEN, "post-de-len", true, PROP_TYPE_U32_ARRAY},
	{POST_DE_BOUND_MIXER, "post-de-bound-mixer", true, PROP_TYPE_U32_ARRAY},
};

enum {
	POST_3DLUT_OFFSET,
	POST_3DLUT_LEN,
	POST_3DLUT_BOUND_MIXER,
	POST_3DLUT_PROP_MAX
};

static struct prop_node post_3dlut_nodes[] = {
	{POST_3DLUT_OFFSET, "post-lut-3d-offset", true, PROP_TYPE_U32_ARRAY},
	{POST_3DLUT_LEN, "post-lut-3d-len", true, PROP_TYPE_U32_ARRAY},
	{POST_3DLUT_BOUND_MIXER, "post-lut-bound-mixer", true, PROP_TYPE_U32_ARRAY},
};

enum {
	POST_GAMMA_OFFSET,
	POST_GAMMA_LEN,
	POST_GAMMA_BOUND_MIXER,
	POST_GAMMA_PROP_MAX
};

static struct prop_node post_gamma_nodes[] = {
	{POST_GAMMA_OFFSET, "post-gamma-offset", true, PROP_TYPE_U32_ARRAY},
	{POST_GAMMA_LEN, "post-gamma-len", true, PROP_TYPE_U32_ARRAY},
	{POST_GAMMA_BOUND_MIXER, "post-gamma-bound-mixer", true, PROP_TYPE_U32_ARRAY},
};

enum {
	POST_HIST_OFFSET,
	POST_HIST_LEN,
	POST_HIST_BOUND_MIXER,
	POST_HIST_PROP_MAX
};

static struct prop_node post_hist_nodes[] = {
	{POST_HIST_OFFSET, "post-histogram-offset", true, PROP_TYPE_U32_ARRAY},
	{POST_HIST_LEN, "post-histogram-len", true, PROP_TYPE_U32_ARRAY},
	{POST_HIST_BOUND_MIXER, "post-histogram-bound-mixer", true, PROP_TYPE_U32_ARRAY},
};

enum {
	POST_SCALER_OFFSET,
	POST_SCALER_LEN,
	POST_SCALER_BOUND_MIXER,
	POST_SCALER_PROP_MAX
};

static struct prop_node post_scale_nodes[] = {
	{POST_SCALER_OFFSET, "post-scaler2d-offset", true, PROP_TYPE_U32_ARRAY},
	{POST_SCALER_LEN, "post-scaler2d-len", true, PROP_TYPE_U32_ARRAY},
	{POST_SCALER_BOUND_MIXER, "post-scaler2d-bound-mixer", true, PROP_TYPE_U32_ARRAY},
};

enum {
	POST_COLOR_MATRIX_OFFSET,
	POST_COLOR_MATRIX_LEN,
	POST_COLOR_MATRIX_BOUND_MIXER,
	POST_COLOR_MATRIX_PROP_MAX
};

static struct prop_node post_color_matrix_nodes[] = {
	{POST_COLOR_MATRIX_OFFSET, "post-color-matrix-offset", true, PROP_TYPE_U32_ARRAY},
	{POST_COLOR_MATRIX_LEN, "post-color-matrix-len", true, PROP_TYPE_U32_ARRAY},
	{POST_COLOR_MATRIX_BOUND_MIXER, "post-color-matrix-bound-mixer", true, PROP_TYPE_U32_ARRAY},
};

enum {
	POST_LPUS_OFFSET,
	POST_LPUS_LEN,
	POST_LPUS_BOUND_MIXER,
	POST_LPUS_PROP_MAX
};

static struct prop_node post_lpus_nodes[] = {
	{POST_LPUS_OFFSET, "post-lpus-offset", true, PROP_TYPE_U32_ARRAY},
	{POST_LPUS_LEN, "post-lpus-len", true, PROP_TYPE_U32_ARRAY},
	{POST_LPUS_BOUND_MIXER, "post-lpus-bound-mixer", true, PROP_TYPE_U32_ARRAY},
};

enum {
	POST_SPR_OFFSET,
	POST_SPR_LEN,
	POST_SPR_BOUND_MIXER,
	POST_SPR_PROP_MAX
};

static struct prop_node post_spr_nodes[] = {
	{POST_SPR_OFFSET, "post-spr-offset", true, PROP_TYPE_U32_ARRAY},
	{POST_SPR_LEN, "post-spr-len", true, PROP_TYPE_U32_ARRAY},
	{POST_SPR_BOUND_MIXER, "post-spr-bound-mixer", true, PROP_TYPE_U32_ARRAY},
};

enum {
	POST_DEMURA_OFFSET,
	POST_DEMURA_LEN,
	POST_DEMURA_BOUND_MIXER,
	POST_DEMURA_PROP_MAX
};

static struct prop_node post_demura_nodes[] = {
	{POST_DEMURA_OFFSET, "post-demura-offset", true, PROP_TYPE_U32_ARRAY},
	{POST_DEMURA_LEN, "post-demura-len", true, PROP_TYPE_U32_ARRAY},
	{POST_DEMURA_BOUND_MIXER, "post-demura-bound-mixer", true, PROP_TYPE_U32_ARRAY},
};

enum {
	POST_DEMURA_DCMP_OFFSET,
	POST_DEMURA_DCMP_LEN,
	POST_DEMURA_DCMP_BOUND_MIXER,
	POST_DEMURA_DCMP_PROP_MAX
};

static struct prop_node post_demura_dcmp_nodes[] = {
	{POST_DEMURA_DCMP_OFFSET, "post-demura-dcmp-offset", true, PROP_TYPE_U32_ARRAY},
	{POST_DEMURA_DCMP_LEN, "post-demura-dcmp-len", true, PROP_TYPE_U32_ARRAY},
	{POST_DEMURA_DCMP_BOUND_MIXER, "post-demura-dcmp-bound-mixer", true, PROP_TYPE_U32_ARRAY},
};

enum {
	POST_DEBURIN_OFFSET,
	POST_DEBURIN_LEN,
	POST_DEBURIN_BOUND_MIXER,
	POST_DEBURIN_PROP_MAX
};

static struct prop_node post_deburnin_nodes[] = {
	{POST_DEBURIN_OFFSET, "post-deburnin-offset", true, PROP_TYPE_U32_ARRAY},
	{POST_DEBURIN_LEN, "post-deburnin-len", true, PROP_TYPE_U32_ARRAY},
	{POST_DEBURIN_BOUND_MIXER, "post-deburnin-bound-mixer", true, PROP_TYPE_U32_ARRAY},
};

enum {
	POST_DEBURIN_DCMP_OFFSET,
	POST_DEBURIN_DCMP_LEN,
	POST_DEBURIN_DCMP_BOUND_MIXER,
	POST_DEBURIN_DCMP_PROP_MAX
};

static struct prop_node post_deburnin_dcmp_nodes[] = {
	{POST_DEBURIN_DCMP_OFFSET, "post-deburnin-dcmp-offset", true, PROP_TYPE_U32_ARRAY},
	{POST_DEBURIN_DCMP_LEN, "post-deburnin-dcmp-len", true, PROP_TYPE_U32_ARRAY},
	{POST_DEBURIN_DCMP_BOUND_MIXER, "post-deburnin-dcmp-bound-mixer", true, PROP_TYPE_U32_ARRAY},
};

enum {
	WB_CORE_OFFSET,
	WB_CORE_LEN,
	WB_CORE_OFFLINE_ID,
	WB_CORE_PROP_MAX
};

/* offline mixer id for wb core */
enum {
	WB_CORE_OFFLINE_MIXER_1 = 1,
	WB_CORE_OFFLINE_MIXER_2 = 2,
	WB_CORE_OFFLINE_MIXER_3 = 3
};

/* the device tree node group definition of wb pipe block */
static struct prop_node wb_core_nodes[] = {
	{WB_CORE_OFFSET, "wb-core-offset", true, PROP_TYPE_U32_ARRAY},
	{WB_CORE_LEN, "wb-core-len", true, PROP_TYPE_U32_ARRAY},
	/* offline mixer id for wb offline mode */
	{WB_CORE_OFFLINE_ID, "wb-core-offline-id", true, PROP_TYPE_U32_ARRAY},
};

static const char *_blk_type_to_str(enum dpu_blk_type type)
{
	int i;

	for (i = 0; i < ARRAY_SIZE(blk_type_str); i++)
		if (type == blk_type_str[i].type)
			return blk_type_str[i].type_str;

	return "invalid_blk_type";
}

static int dpu_parse_alloc_hw_common(struct prop_data *prop_data, int offset_index,
		struct dpu_cap *dpu_cap, const struct dpu_hw_res_caps_info *hw_caps_info)
{
	enum dpu_blk_type type = hw_caps_info->type;
	u32 prop_count = prop_data[offset_index].counts;

	if (prop_count != hw_caps_info->blk_num) {
		DPU_ERROR("wrong %s property count %d/%d\n",
			_blk_type_to_str(type), prop_count, hw_caps_info->blk_num);
		return -EINVAL;
	}

	dpu_cap->hw_base[type] = kcalloc(prop_count, sizeof(struct dpu_hw_base), GFP_KERNEL);
	if (!dpu_cap->hw_base[type]) {
		DPU_ERROR("failed to alloc hw_base memory\n");
		return -EINVAL;
	}

	return 0;
}

static int dpu_parse_base_iomem(struct platform_device *pdev,
		struct dpu_iomem *dpu_mem)
{
	static const char *base_name = "dpu_base";
	void __iomem *iomem_ptr;
	struct resource *res;
	u32 size;

	iomem_ptr = dpu_iomem_remap(pdev, base_name);
	if (IS_ERR_OR_NULL(iomem_ptr))
		return -ENXIO;

	size = dpu_iomem_size(pdev, base_name);
	if (!size)
		return -ENXIO;

	res = platform_get_resource_byname(pdev, IORESOURCE_MEM, base_name);

	dpu_mem->base = iomem_ptr;
	dpu_mem->addr = (u32)res->start;
	dpu_mem->len = size;

	return 0;
}

int dpu_parse_common_blk(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info)
{
	struct dpu_hw_base *hw_base;
	struct prop_data *prop_data;
	u32 prop_count = 0;
	enum dpu_blk_type type;
	int i;
	int ret;

	if (!np || !dpu_cap || !hw_caps_info) {
		DPU_ERROR("invalid parameters, %pK, %pK, %pK\n", np, dpu_cap, hw_caps_info);
		return -EINVAL;
	}

	type = hw_caps_info->type;

	prop_data = kcalloc(REG_PROP_MAX, sizeof(*prop_data), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prop_data))
		return -ENOMEM;

	dpu_common_nodes[REG_OFFSET].name = hw_caps_info->prop_offset_name;
	dpu_common_nodes[REG_LEN].name = hw_caps_info->prop_len_name;

	ret = dpu_parse_dt_nodes(np, dpu_common_nodes, REG_PROP_MAX, prop_data);
	if (ret) {
		DPU_ERROR("failed to parse %s, %d\n", _blk_type_to_str(type), ret);
		goto error;
	}

	ret = dpu_parse_alloc_hw_common(prop_data, REG_OFFSET, dpu_cap, hw_caps_info);
	if (ret)
		goto error;

	prop_count = prop_data[REG_OFFSET].counts;

	for (i = 0; i < prop_count; i++) {
		hw_base = &dpu_cap->hw_base[type][i];

		snprintf(hw_base->name, MAX_NAME_LEN, "%s_%d", _blk_type_to_str(type), i);
		hw_base->id = i;
		hw_base->addr = prop_data[REG_OFFSET].value[i];
		hw_base->len = prop_data[REG_LEN].value[i];

		DPU_DEBUG("name :%s, id: %d, addr: %x, len: %x\n",
				hw_base->name,
				hw_base->id,
				hw_base->addr,
				hw_base->len);
	}
	dpu_cap->blk_num[type] = prop_count;
	dpu_common_nodes[REG_OFFSET].name = NULL;
	dpu_common_nodes[REG_LEN].name = NULL;

error:
	kfree(prop_data);
	return ret;
}

int dpu_parse_rch(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info)
{
	struct dpu_hw_base *rch_base;
	struct prop_data *prop_data;
	enum dpu_blk_type type;
	u32 prop_count = 0;
	int i;
	int ret;

	if (!np || !dpu_cap || !hw_caps_info) {
		DPU_ERROR("invalid parameters, %pK, %pK, %pK\n", np, dpu_cap, hw_caps_info);
		return -EINVAL;
	}

	type = hw_caps_info->type;

	prop_data = kcalloc(RCH_PROP_MAX, sizeof(*prop_data), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prop_data))
		return -ENOMEM;

	ret = dpu_parse_dt_nodes(np, rch_nodes, RCH_PROP_MAX, prop_data);
	if (ret) {
		DPU_ERROR("failed to parse rch nodes %d\n", ret);
		goto error;
	}

	ret = dpu_parse_alloc_hw_common(prop_data, RCH_OFFSET, dpu_cap, hw_caps_info);
	if (ret)
		goto error;

	prop_count = prop_data[RCH_OFFSET].counts;

	for (i = 0; i < prop_count; i++) {
		rch_base = &dpu_cap->hw_base[type][i];

		if (!strcmp(prop_data[RCH_TYPE].string[i], "rch_g")) {
			rch_base->id = RCH_G_0 + i;
			set_bit(RCH_G, &rch_base->features);
			snprintf(rch_base->name, MAX_NAME_LEN, "%s_%d",
					prop_data[RCH_TYPE].string[i], i);
		} else if (!strcmp(prop_data[RCH_TYPE].string[i], "rch_v_lite")) {
			rch_base->id = RCH_G_0 + i;
			set_bit(RCH_V_LITE, &rch_base->features);
			snprintf(rch_base->name, MAX_NAME_LEN, "%s_%d",
					prop_data[RCH_TYPE].string[i], i);
		} else if (!strcmp(prop_data[RCH_TYPE].string[i], "rch_v_full")) {
			rch_base->id = RCH_G_0 + i;
			set_bit(RCH_V_FULL, &rch_base->features);
			snprintf(rch_base->name, MAX_NAME_LEN, "%s_%d",
					prop_data[RCH_TYPE].string[i], i);
		} else {
			DPU_ERROR("unsupported rch type: %s\n",
					prop_data[RCH_TYPE].string[i]);
			ret = -EINVAL;
			goto error;
		}

		rch_base->addr = prop_data[RCH_OFFSET].value[i];
		rch_base->len = prop_data[RCH_LEN].value[i];

		DPU_DEBUG("name: %s, id: %d, addr: 0x%08x, len: %d\n",
				rch_base->name, rch_base->id,
				rch_base->addr, rch_base->len);
		DPU_DEBUG("name: %s, features: 0x%lx\n",
				rch_base->name, rch_base->features);
	}

	dpu_cap->blk_num[type] = prop_count;

error:
	kfree(prop_data);
	return ret;
}

int dpu_parse_prepipe_top(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info)
{
	struct dpu_hw_base *base;
	struct prop_data *prop_data;
	enum dpu_blk_type type;
	u32 prop_count = 0;
	int i;
	int ret;

	if (!np || !dpu_cap || !hw_caps_info) {
		DPU_ERROR("invalid parameters, %pK, %pK, %pK\n", np, dpu_cap, hw_caps_info);
		return -EINVAL;
	}

	type = hw_caps_info->type;

	prop_data = kcalloc(PREPIPE_TOP_PROP_MAX, sizeof(*prop_data), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prop_data))
		return -ENOMEM;

	ret = dpu_parse_dt_nodes(np, prepipe_top_nodes, PREPIPE_TOP_PROP_MAX, prop_data);
	if (ret) {
		DPU_ERROR("failed to parse prepipe_top nodes %d\n", ret);
		goto error;
	}

	ret = dpu_parse_alloc_hw_common(prop_data, PREPIPE_TOP_OFFSET, dpu_cap, hw_caps_info);
	if (ret)
		goto error;

	prop_count = prop_data[PREPIPE_TOP_OFFSET].counts;

	for (i = 0; i < prop_count; i++) {
		base = &dpu_cap->hw_base[type][i];

		if (!strcmp(prop_data[PREPIPE_TOP_TYPE].string[i], "prepipe_top_lite")) {
			set_bit(PREPIPE_TOP_LITE, &base->features);
		} else if (!strcmp(prop_data[PREPIPE_TOP_TYPE].string[i], "prepipe_top_full")) {
			set_bit(PREPIPE_TOP_FULL, &base->features);
		} else {
			DPU_ERROR("unsupported prepipe top type: %s\n",
					prop_data[PREPIPE_TOP_TYPE].string[i]);
			ret = -EINVAL;
			goto error;
		}
		base->id = prop_data[PREPIPE_TOP_BOUND_RCH].value[i];
		base->addr = prop_data[PREPIPE_TOP_OFFSET].value[i];
		base->len = prop_data[PREPIPE_TOP_LEN].value[i];
		snprintf(base->name, MAX_NAME_LEN, "rch%d-prepipe", base->id);

		DPU_DEBUG("name: %s, id: %d, addr: 0x%08x, len: %d, features: 0x%lx\n",
				base->name, base->id, base->addr, base->len, base->features);
	}

	dpu_cap->blk_num[type] = prop_count;

error:
	kfree(prop_data);
	return ret;
}

int dpu_parse_pre_scaler(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info)
{
	struct dpu_hw_base *base;
	struct prop_data *prop_data;
	enum dpu_blk_type type;
	u32 prop_count = 0;
	int i;
	int ret;

	if (!np || !dpu_cap || !hw_caps_info) {
		DPU_ERROR("invalid parameters, %pK, %pK, %pK\n", np, dpu_cap, hw_caps_info);
		return -EINVAL;
	}

	type = hw_caps_info->type;

	prop_data = kcalloc(PRE_SCALER_PROP_MAX, sizeof(*prop_data), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prop_data))
		return -ENOMEM;

	ret = dpu_parse_dt_nodes(np, pre_scaler_nodes, PRE_SCALER_PROP_MAX, prop_data);
	if (ret) {
		DPU_ERROR("failed to parse pre scaler nodes %d\n", ret);
		goto error;
	}

	ret = dpu_parse_alloc_hw_common(prop_data, PRE_SCALER_OFFSET, dpu_cap, hw_caps_info);
	if (ret)
		goto error;

	prop_count = prop_data[PRE_SCALER_OFFSET].counts;

	for (i = 0; i < prop_count; i++) {
		base = &dpu_cap->hw_base[type][i];
		base->id = prop_data[PRE_SCALER_BOUND_RCH].value[i];
		base->addr = prop_data[PRE_SCALER_OFFSET].value[i];
		base->len = prop_data[PRE_SCALER_LEN].value[i];
		snprintf(base->name, MAX_NAME_LEN, "rch%d-scaler", base->id);

		DPU_DEBUG("name: %s, id: %d, addr: 0x%08x, len: %d, features: 0x%lx\n",
				base->name, base->id, base->addr, base->len, base->features);
	}

	dpu_cap->blk_num[type] = prop_count;

error:
	kfree(prop_data);
	return ret;
}

int dpu_parse_tm(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info)
{
	struct dpu_hw_base *base;
	struct prop_data *prop_data;
	enum dpu_blk_type type;
	u32 prop_count = 0;
	int i;
	int ret;

	if (!np || !dpu_cap || !hw_caps_info) {
		DPU_ERROR("invalid parameters, %pK, %pK, %pK\n", np, dpu_cap, hw_caps_info);
		return -EINVAL;
	}

	type = hw_caps_info->type;

	prop_data = kcalloc(TM_PROP_MAX, sizeof(*prop_data), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prop_data))
		return -ENOMEM;

	ret = dpu_parse_dt_nodes(np, tm_nodes, TM_PROP_MAX, prop_data);
	if (ret) {
		DPU_ERROR("failed to parse tm nodes %d\n", ret);
		goto error;
	}

	ret = dpu_parse_alloc_hw_common(prop_data, TM_OFFSET, dpu_cap, hw_caps_info);
	if (ret)
		goto error;

	prop_count = prop_data[TM_OFFSET].counts;

	for (i = 0; i < prop_count; i++) {
		base = &dpu_cap->hw_base[type][i];
		if (!strcmp(prop_data[TM_TYPE].string[i], "tm")) {
			set_bit(FEATURE_TM, &base->features);
		} else if (!strcmp(prop_data[TM_TYPE].string[i], "tm_lite")) {
			set_bit(FEATURE_TM_LITE, &base->features);
		} else {
			DPU_ERROR("unsupported tm type: %s\n",
					prop_data[TM_TYPE].string[i]);
			ret = -EINVAL;
			goto error;
		}
		base->id = prop_data[TM_BOUND_RCH].value[i];
		base->addr = prop_data[TM_OFFSET].value[i];
		base->len = prop_data[TM_LEN].value[i];
		snprintf(base->name, MAX_NAME_LEN, "rch%d-tm", base->id);

		DPU_DEBUG("name: %s, id: %d, addr: 0x%08x, len: %d, features: 0x%lx\n",
				base->name, base->id, base->addr, base->len, base->features);
	}

	dpu_cap->blk_num[type] = prop_count;

error:
	kfree(prop_data);
	return ret;
}

int dpu_parse_pre_lut3d(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info)
{
	struct dpu_hw_base *base;
	struct prop_data *prop_data;
	enum dpu_blk_type type;
	u32 prop_count = 0;
	int i;
	int ret;

	if (!np || !dpu_cap || !hw_caps_info) {
		DPU_ERROR("invalid parameters, %pK, %pK, %pK\n", np, dpu_cap, hw_caps_info);
		return -EINVAL;
	}

	type = hw_caps_info->type;

	prop_data = kcalloc(PRE_LUT3D_PROP_MAX, sizeof(*prop_data), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prop_data))
		return -ENOMEM;

	ret = dpu_parse_dt_nodes(np, pre_lut3d_nodes, PRE_LUT3D_PROP_MAX, prop_data);
	if (ret) {
		DPU_ERROR("failed to parse pre lut3d nodes %d\n", ret);
		goto error;
	}

	ret = dpu_parse_alloc_hw_common(prop_data, PRE_LUT3D_OFFSET, dpu_cap, hw_caps_info);
	if (ret)
		goto error;

	prop_count = prop_data[PRE_LUT3D_OFFSET].counts;

	for (i = 0; i < prop_count; i++) {
		base = &dpu_cap->hw_base[type][i];
		base->id = prop_data[PRE_LUT3D_BOUND_RCH].value[i];
		base->addr = prop_data[PRE_LUT3D_OFFSET].value[i];
		base->len = prop_data[PRE_LUT3D_LEN].value[i];
		snprintf(base->name, MAX_NAME_LEN, "rch%d-lut3d", base->id);

		DPU_DEBUG("name: %s, id: %d, addr: 0x%08x, len: %d, features: 0x%lx\n",
				base->name, base->id, base->addr, base->len, base->features);
	}

	dpu_cap->blk_num[type] = prop_count;

error:
	kfree(prop_data);
	return ret;
}

int dpu_parse_pre_hist(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info)
{
	struct dpu_hw_base *base;
	struct prop_data *prop_data;
	enum dpu_blk_type type;
	u32 prop_count = 0;
	int i;
	int ret;

	if (!np || !dpu_cap || !hw_caps_info) {
		DPU_ERROR("invalid parameters, %pK, %pK, %pK\n", np, dpu_cap, hw_caps_info);
		return -EINVAL;
	}

	type = hw_caps_info->type;

	prop_data = kcalloc(PRE_HIST_PROP_MAX, sizeof(*prop_data), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prop_data))
		return -ENOMEM;

	ret = dpu_parse_dt_nodes(np, pre_hist_nodes, PRE_HIST_PROP_MAX, prop_data);
	if (ret) {
		DPU_ERROR("failed to parse pre hist nodes %d\n", ret);
		goto error;
	}

	ret = dpu_parse_alloc_hw_common(prop_data, PRE_HIST_OFFSET, dpu_cap, hw_caps_info);
	if (ret)
		goto error;

	prop_count = prop_data[PRE_HIST_OFFSET].counts;

	for (i = 0; i < prop_count; i++) {
		base = &dpu_cap->hw_base[type][i];
		base->id = prop_data[PRE_HIST_BOUND_RCH].value[i];
		base->addr = prop_data[PRE_HIST_OFFSET].value[i];
		base->len = prop_data[PRE_HIST_LEN].value[i];
		snprintf(base->name, MAX_NAME_LEN, "rch%d-hist", base->id);

		DPU_DEBUG("name: %s, id: %d, addr: 0x%08x, len: %d, features: 0x%lx\n",
				base->name, base->id, base->addr, base->len, base->features);
	}
	dpu_cap->blk_num[type] = prop_count;

error:
	kfree(prop_data);
	return ret;
}

int dpu_parse_mixer(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info)
{
	struct dpu_hw_base *mixer_base;
	struct prop_data *prop_data;
	enum dpu_blk_type type;
	u32 prop_count = 0;
	int i;
	int ret;

	if (!np || !dpu_cap || !hw_caps_info) {
		DPU_ERROR("invalid parameters, %pK, %pK, %pK\n", np, dpu_cap, hw_caps_info);
		return -EINVAL;
	}

	type = hw_caps_info->type;

	prop_data = kcalloc(MIXER_PROP_MAX, sizeof(*prop_data), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prop_data))
		return -ENOMEM;

	ret = dpu_parse_dt_nodes(np, mixer_nodes, MIXER_PROP_MAX, prop_data);
	if (ret) {
		DPU_ERROR("failed to parse mixer nodes %d\n", ret);
		goto error;
	}

	ret = dpu_parse_alloc_hw_common(prop_data, MIXER_OFFSET, dpu_cap, hw_caps_info);
	if (ret)
		goto error;

	prop_count = prop_data[MIXER_OFFSET].counts;

	for (i = 0; i < prop_count; i++) {
		mixer_base = &dpu_cap->hw_base[type][i];
		if (!strcmp(prop_data[MIXER_TYPE].string[i], "primary")) {
			mixer_base->id = MIXER_0 + i;
			set_bit(MIXER_PRIMARY, &mixer_base->features);
			snprintf(mixer_base->name, MAX_NAME_LEN, "%s_%d",
					"mixer", mixer_base->id);
		} else if (!strcmp(prop_data[MIXER_TYPE].string[i], "secondary")) {
			mixer_base->id = MIXER_0 + i;
			set_bit(MIXER_SECONDARY, &mixer_base->features);
			snprintf(mixer_base->name, MAX_NAME_LEN, "%s_%d",
					"mixer", mixer_base->id);
		}  else if (!strcmp(prop_data[MIXER_TYPE].string[i], "third")) {
			mixer_base->id = MIXER_0 + i;
			set_bit(MIXER_THIRD, &mixer_base->features);
			snprintf(mixer_base->name, MAX_NAME_LEN, "%s_%d",
					"mixer", mixer_base->id);
		} else if (!strcmp(prop_data[MIXER_TYPE].string[i], "fourth")) {
			mixer_base->id = MIXER_0 + i;
			set_bit(MIXER_FOURTH, &mixer_base->features);
			snprintf(mixer_base->name, MAX_NAME_LEN, "%s_%d",
					"mixer", mixer_base->id);
		} else if (!strcmp(prop_data[MIXER_TYPE].string[i], "fifth")) {
			mixer_base->id = MIXER_0 + i;
			set_bit(MIXER_FIFTH, &mixer_base->features);
			snprintf(mixer_base->name, MAX_NAME_LEN, "%s_%d",
					"mixer", mixer_base->id);
		} else if (!strcmp(prop_data[MIXER_TYPE].string[i], "sixth")) {
			mixer_base->id = MIXER_0 + i;
			set_bit(MIXER_SIXTH, &mixer_base->features);
			snprintf(mixer_base->name, MAX_NAME_LEN, "%s_%d",
					"mixer", mixer_base->id);
		}

		mixer_base->addr = prop_data[MIXER_OFFSET].value[i];
		mixer_base->len = prop_data[MIXER_LEN].value[i];

		DPU_DEBUG("name: %s, id: %d, addr: 0x%08x, len: %d\n",
				mixer_base->name, mixer_base->id,
				mixer_base->addr, mixer_base->len);
		DPU_DEBUG("name: %s, features: 0x%lx\n",
				mixer_base->name, mixer_base->features);
	}

	dpu_cap->blk_num[type] = prop_count;

error:
	kfree(prop_data);
	return ret;
}

int dpu_parse_outctrl_pre_cmps(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info)
{
	struct dpu_hw_base *outctrl_pre_cmps_base;
	struct prop_data *prop_data;
	enum dpu_blk_type type;
	u32 prop_count = 0;
	int i;
	int ret;

	if (!np || !dpu_cap || !hw_caps_info) {
		DPU_ERROR("invalid parameters, %pK, %pK, %pK\n", np, dpu_cap, hw_caps_info);
		return -EINVAL;
	}

	type = hw_caps_info->type;

	prop_data = kcalloc(OUTCTRL_PRE_CMPS_PRO_MAX, sizeof(*prop_data), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prop_data))
		return -ENOMEM;

	ret = dpu_parse_dt_nodes(np, outctrl_pre_cmps_nodes, OUTCTRL_PRE_CMPS_PRO_MAX, prop_data);
	if (ret) {
		DPU_ERROR("failed to parse outctrl_pre_cmps nodes %d\n", ret);
		goto error;
	}

	ret = dpu_parse_alloc_hw_common(prop_data, OUTCTRL_PRE_CMPS_OFFSET, dpu_cap, hw_caps_info);
	if (ret)
		goto error;

	prop_count = prop_data[OUTCTRL_PRE_CMPS_OFFSET].counts;

	for (i = 0; i < prop_count; i++) {
		outctrl_pre_cmps_base = &dpu_cap->hw_base[type][i];

		outctrl_pre_cmps_base->id = prop_data[OUTCTRL_PRE_CMPS_TYPE].value[i];
		outctrl_pre_cmps_base->addr = prop_data[OUTCTRL_PRE_CMPS_OFFSET].value[i];
		outctrl_pre_cmps_base->len = prop_data[OUTCTRL_PRE_CMPS_LEN].value[i];
		snprintf(outctrl_pre_cmps_base->name, MAX_NAME_LEN, "outctrl%d-pre_cmps",
				outctrl_pre_cmps_base->id);

		DPU_DEBUG("name: %s, id: %d, addr: 0x%08x, len: %d\n",
				outctrl_pre_cmps_base->name, outctrl_pre_cmps_base->id,
				outctrl_pre_cmps_base->addr, outctrl_pre_cmps_base->len);
	}

	dpu_cap->blk_num[type] = prop_count;

error:
	kfree(prop_data);
	return ret;
}

int dpu_parse_post_pipe_top(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info)
{
	struct dpu_hw_base *base;
	struct prop_data *prop_data;
	enum dpu_blk_type type;
	u32 prop_count = 0;
	int i;
	int ret;

	if (!np || !dpu_cap || !hw_caps_info) {
		DPU_ERROR("invalid parameters, %pK, %pK, %pK\n", np, dpu_cap, hw_caps_info);
		return -EINVAL;
	}

	type = hw_caps_info->type;

	prop_data = kcalloc(POST_PIPE_TOP_PROP_MAX, sizeof(*prop_data), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prop_data))
		return -ENOMEM;

	ret = dpu_parse_dt_nodes(np, post_pipe_top_nodes,
			POST_PIPE_TOP_PROP_MAX, prop_data);
	if (ret) {
		DPU_ERROR("failed to parse post_pipe_top nodes %d\n", ret);
		goto error;
	}

	ret = dpu_parse_alloc_hw_common(prop_data, POST_PIPE_TOP_OFFSET, dpu_cap, hw_caps_info);
	if (ret)
		goto error;

	prop_count = prop_data[POST_PIPE_TOP_OFFSET].counts;

	for (i = 0; i < prop_count; i++) {
		base = &dpu_cap->hw_base[type][i];

		base->id = prop_data[POST_PIPE_TOP_BOUND_MIXER].value[i];
		base->addr = prop_data[POST_PIPE_TOP_OFFSET].value[i];
		base->len = prop_data[POST_PIPE_TOP_LEN].value[i];
		snprintf(base->name, MAX_NAME_LEN, "mixer%d-postpipe-top", base->id);

		DPU_DEBUG("name: %s, id: %d, addr: 0x%08x, len: %d\n",
				base->name, base->id, base->addr, base->len);
	}

	dpu_cap->blk_num[type] = prop_count;

error:
	kfree(prop_data);
	return ret;
}

int dpu_parse_post_3dlut(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info)
{
	struct dpu_hw_base *base;
	struct prop_data *prop_data;
	enum dpu_blk_type type;
	u32 prop_count = 0;
	int i;
	int ret;

	if (!np || !dpu_cap || !hw_caps_info) {
		DPU_ERROR("invalid parameters, %pK, %pK, %pK\n", np, dpu_cap, hw_caps_info);
		return -EINVAL;
	}

	type = hw_caps_info->type;

	prop_data = kcalloc(POST_3DLUT_PROP_MAX, sizeof(*prop_data), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prop_data))
		return -ENOMEM;

	ret = dpu_parse_dt_nodes(np, post_3dlut_nodes,
			POST_3DLUT_PROP_MAX, prop_data);
	if (ret) {
		DPU_ERROR("failed to parse post_3dlut nodes %d\n", ret);
		goto error;
	}

	ret = dpu_parse_alloc_hw_common(prop_data, POST_3DLUT_OFFSET, dpu_cap, hw_caps_info);
	if (ret)
		goto error;

	prop_count = prop_data[POST_3DLUT_OFFSET].counts;

	for (i = 0; i < prop_count; i++) {
		base = &dpu_cap->hw_base[type][i];

		base->addr = prop_data[POST_3DLUT_OFFSET].value[i];
		base->len = prop_data[POST_3DLUT_LEN].value[i];
		base->id = prop_data[POST_3DLUT_BOUND_MIXER].value[i];
		snprintf(base->name, MAX_NAME_LEN, "mixer%d-3dlut", base->id);

		DPU_DEBUG("name: %s, id: %d, addr: 0x%08x, len: %d\n",
				base->name, base->id, base->addr, base->len);
	}

	dpu_cap->blk_num[type] = prop_count;

error:
	kfree(prop_data);
	return ret;
}

int dpu_parse_post_gamma(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info)
{
	struct dpu_hw_base *base;
	struct prop_data *prop_data;
	enum dpu_blk_type type;
	u32 prop_count = 0;
	int i;
	int ret;

	if (!np || !dpu_cap || !hw_caps_info) {
		DPU_ERROR("invalid parameters, %pK, %pK, %pK\n", np, dpu_cap, hw_caps_info);
		return -EINVAL;
	}

	type = hw_caps_info->type;

	prop_data = kcalloc(POST_GAMMA_PROP_MAX, sizeof(*prop_data), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prop_data))
		return -ENOMEM;

	ret = dpu_parse_dt_nodes(np, post_gamma_nodes,
			POST_GAMMA_PROP_MAX, prop_data);
	if (ret) {
		DPU_ERROR("failed to parse post_gamma nodes %d\n", ret);
		goto error;
	}

	ret = dpu_parse_alloc_hw_common(prop_data, POST_GAMMA_OFFSET, dpu_cap, hw_caps_info);
	if (ret)
		goto error;

	prop_count = prop_data[POST_GAMMA_OFFSET].counts;

	for (i = 0; i < prop_count; i++) {
		base = &dpu_cap->hw_base[type][i];

		base->addr = prop_data[POST_GAMMA_OFFSET].value[i];
		base->len = prop_data[POST_GAMMA_LEN].value[i];
		base->id = prop_data[POST_GAMMA_BOUND_MIXER].value[i];
		snprintf(base->name, MAX_NAME_LEN, "mixer%d-gamma", base->id);

		DPU_DEBUG("name: %s, id: %d, addr: 0x%08x, len: %d\n",
				base->name, base->id, base->addr, base->len);
	}

	dpu_cap->blk_num[type] = prop_count;

error:
	kfree(prop_data);
	return ret;
}

int dpu_parse_post_hist(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info)
{
	struct dpu_hw_base *base;
	struct prop_data *prop_data;
	enum dpu_blk_type type;
	u32 prop_count = 0;
	int i;
	int ret;

	if (!np || !dpu_cap || !hw_caps_info) {
		DPU_ERROR("invalid parameters, %pK, %pK, %pK\n", np, dpu_cap, hw_caps_info);
		return -EINVAL;
	}

	type = hw_caps_info->type;

	prop_data = kcalloc(POST_HIST_PROP_MAX, sizeof(*prop_data), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prop_data))
		return -ENOMEM;

	ret = dpu_parse_dt_nodes(np, post_hist_nodes,
			POST_HIST_PROP_MAX, prop_data);
	if (ret) {
		DPU_ERROR("failed to parse post_hist nodes %d\n", ret);
		goto error;
	}

	ret = dpu_parse_alloc_hw_common(prop_data, POST_HIST_OFFSET, dpu_cap, hw_caps_info);
	if (ret)
		goto error;

	prop_count = prop_data[POST_HIST_OFFSET].counts;

	for (i = 0; i < prop_count; i++) {
		base = &dpu_cap->hw_base[type][i];

		base->addr = prop_data[POST_HIST_OFFSET].value[i];
		base->len = prop_data[POST_HIST_LEN].value[i];
		base->id = prop_data[POST_HIST_BOUND_MIXER].value[i];
		snprintf(base->name, MAX_NAME_LEN, "mixer%d-hist", base->id);

		DPU_DEBUG("name: %s, id: %d, addr: 0x%08x, len: %d\n",
				base->name, base->id, base->addr, base->len);
	}

	dpu_cap->blk_num[type] = prop_count;

error:
	kfree(prop_data);
	return ret;
}

int dpu_parse_post_scaler(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info)
{
	struct dpu_hw_base *base;
	struct prop_data *prop_data;
	enum dpu_blk_type type;
	u32 prop_count = 0;
	int i;
	int ret;

	if (!np || !dpu_cap || !hw_caps_info) {
		DPU_ERROR("invalid parameters, %pK, %pK, %pK\n", np, dpu_cap, hw_caps_info);
		return -EINVAL;
	}

	type = hw_caps_info->type;

	prop_data = kcalloc(POST_SCALER_PROP_MAX, sizeof(*prop_data), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prop_data))
		return -ENOMEM;

	ret = dpu_parse_dt_nodes(np, post_scale_nodes,
			POST_SCALER_PROP_MAX, prop_data);
	if (ret) {
		DPU_ERROR("failed to parse post_scale nodes %d\n", ret);
		goto error;
	}

	ret = dpu_parse_alloc_hw_common(prop_data, POST_SCALER_OFFSET, dpu_cap, hw_caps_info);
	if (ret)
		goto error;

	prop_count = prop_data[POST_SCALER_OFFSET].counts;

	for (i = 0; i < prop_count; i++) {
		base = &dpu_cap->hw_base[type][i];

		base->addr = prop_data[POST_SCALER_OFFSET].value[i];
		base->len = prop_data[POST_SCALER_LEN].value[i];
		base->id = prop_data[POST_SCALER_BOUND_MIXER].value[i];
		snprintf(base->name, MAX_NAME_LEN, "mixer%d-scaler", base->id);

		DPU_DEBUG("name: %s, id: %d, addr: 0x%08x, len: %d\n",
				base->name, base->id, base->addr, base->len);
	}

	dpu_cap->blk_num[type] = prop_count;

error:
	kfree(prop_data);
	return ret;
}

int dpu_parse_pre_de(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info)
{
	struct dpu_hw_base *base;
	struct prop_data *prop_data;
	enum dpu_blk_type type;
	u32 prop_count = 0;
	int i;
	int ret;

	if (!np || !dpu_cap || !hw_caps_info) {
		DPU_ERROR("invalid parameters, %pK, %pK, %pK\n", np, dpu_cap, hw_caps_info);
		return -EINVAL;
	}

	type = hw_caps_info->type;

	prop_data = kcalloc(PRE_DE_PROP_MAX, sizeof(*prop_data), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prop_data))
		return -ENOMEM;

	ret = dpu_parse_dt_nodes(np, pre_de_nodes, PRE_DE_PROP_MAX, prop_data);
	if (ret) {
		DPU_ERROR("failed to parse pre de nodes %d\n", ret);
		goto error;
	}

	ret = dpu_parse_alloc_hw_common(prop_data, PRE_DE_OFFSET, dpu_cap, hw_caps_info);
	if (ret)
		goto error;

	prop_count = prop_data[PRE_DE_OFFSET].counts;

	for (i = 0; i < prop_count; i++) {
		base = &dpu_cap->hw_base[type][i];
		base->id = prop_data[PRE_DE_BOUND_RCH].value[i];
		base->addr = prop_data[PRE_DE_OFFSET].value[i];
		base->len = prop_data[PRE_DE_LEN].value[i];
		snprintf(base->name, MAX_NAME_LEN, "rch%d-de", base->id);

		DPU_DEBUG("name: %s, id: %d, addr: 0x%08x, len: %d, features: 0x%lx\n",
				base->name, base->id, base->addr, base->len, base->features);
	}
	dpu_cap->blk_num[type] = prop_count;

error:
	kfree(prop_data);
	return ret;
}

int dpu_parse_pre_cmlite(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info)
{
	struct dpu_hw_base *base;
	struct prop_data *prop_data;
	enum dpu_blk_type type;
	u32 prop_count = 0;
	int i;
	int ret;

	if (!np || !dpu_cap || !hw_caps_info) {
		DPU_ERROR("invalid parameters, %pK, %pK, %pK\n", np, dpu_cap, hw_caps_info);
		return -EINVAL;
	}

	type = hw_caps_info->type;

	prop_data = kcalloc(PRE_CMLITE_PROP_MAX, sizeof(*prop_data), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prop_data))
		return -ENOMEM;

	ret = dpu_parse_dt_nodes(np, pre_cmlite_nodes, PRE_CMLITE_PROP_MAX, prop_data);
	if (ret) {
		DPU_ERROR("failed to parse pre cmlite nodes %d\n", ret);
		goto error;
	}

	ret = dpu_parse_alloc_hw_common(prop_data, PRE_CMLITE_OFFSET, dpu_cap, hw_caps_info);
	if (ret)
		goto error;

	prop_count = prop_data[PRE_CMLITE_OFFSET].counts;

	for (i = 0; i < prop_count; i++) {
		base = &dpu_cap->hw_base[type][i];
		base->id = prop_data[PRE_CMLITE_BOUND_RCH].value[i];
		base->addr = prop_data[PRE_CMLITE_OFFSET].value[i];
		base->len = prop_data[PRE_CMLITE_LEN].value[i];
		snprintf(base->name, MAX_NAME_LEN, "rch%d-cmlite", base->id);

		DPU_DEBUG("name: %s, id: %d, addr: 0x%08x, len: %d, features: 0x%lx\n",
				base->name, base->id, base->addr, base->len, base->features);
	}
	dpu_cap->blk_num[type] = prop_count;

error:
	kfree(prop_data);
	return ret;
}

int dpu_parse_pre_scaler1d(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info)
{
	struct dpu_hw_base *base;
	struct prop_data *prop_data;
	enum dpu_blk_type type;
	u32 prop_count = 0;
	int i;
	int ret;

	if (!np || !dpu_cap || !hw_caps_info) {
		DPU_ERROR("invalid parameters, %pK, %pK, %pK\n", np, dpu_cap, hw_caps_info);
		return -EINVAL;
	}

	type = hw_caps_info->type;

	prop_data = kcalloc(PRE_SCALER_1D_PROP_MAX, sizeof(*prop_data), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prop_data))
		return -ENOMEM;

	ret = dpu_parse_dt_nodes(np, pre_scaler1d_nodes, PRE_SCALER_1D_PROP_MAX, prop_data);
	if (ret) {
		DPU_ERROR("failed to parse pre scaler1d nodes %d\n", ret);
		goto error;
	}

	ret = dpu_parse_alloc_hw_common(prop_data, PRE_SCALER_1D_OFFSET, dpu_cap, hw_caps_info);
	if (ret)
		goto error;

	prop_count = prop_data[PRE_SCALER_1D_OFFSET].counts;

	for (i = 0; i < prop_count; i++) {
		base = &dpu_cap->hw_base[type][i];
		base->id = prop_data[PRE_SCALER_1D_BOUND_RCH].value[i];
		base->addr = prop_data[PRE_SCALER_1D_OFFSET].value[i];
		base->len = prop_data[PRE_SCALER_1D_LEN].value[i];
		snprintf(base->name, MAX_NAME_LEN, "rch%d-scaler1d", base->id);

		DPU_DEBUG("name: %s, id: %d, addr: 0x%08x, len: %d, features: 0x%lx\n",
				base->name, base->id, base->addr, base->len, base->features);
	}
	dpu_cap->blk_num[type] = prop_count;

error:
	kfree(prop_data);
	return ret;
}

int dpu_parse_pre_ltm(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info)
{
	struct dpu_hw_base *base;
	struct prop_data *prop_data;
	enum dpu_blk_type type;
	u32 prop_count = 0;
	int i;
	int ret;

	if (!np || !dpu_cap) {
		DPU_ERROR("invalid parameters, %pK, %pK\n", np, dpu_cap);
		return -EINVAL;
	}

	type = hw_caps_info->type;

	prop_data = kcalloc(PRE_LTM_PROP_MAX, sizeof(*prop_data), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prop_data))
		return -ENOMEM;

	ret = dpu_parse_dt_nodes(np, pre_ltm_nodes, PRE_LTM_PROP_MAX, prop_data);
	if (ret) {
		DPU_ERROR("failed to parse pre ltm nodes %d\n", ret);
		goto error;
	}

	ret = dpu_parse_alloc_hw_common(prop_data, PRE_LTM_OFFSET, dpu_cap, hw_caps_info);
	if (ret)
		goto error;

	prop_count = prop_data[PRE_LTM_OFFSET].counts;

	for (i = 0; i < prop_count; i++) {
		base = &dpu_cap->hw_base[type][i];
		base->id = prop_data[PRE_LTM_BOUND_RCH].value[i];
		base->addr = prop_data[PRE_LTM_OFFSET].value[i];
		base->len = prop_data[PRE_LTM_LEN].value[i];
		snprintf(base->name, MAX_NAME_LEN, "rch%d-ltm", base->id);

		DPU_DEBUG("name: %s, id: %d, addr: 0x%08x, len: %d, features: 0x%lx\n",
				base->name, base->id, base->addr, base->len, base->features);
	}
	dpu_cap->blk_num[type] = prop_count;

error:
	kfree(prop_data);
	return ret;
}

int dpu_parse_pre_hwblur(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info)
{
	struct dpu_hw_base *base;
	struct prop_data *prop_data;
	u32 prop_count = 0;
	enum dpu_blk_type type;
	int i;
	int ret;

	if (!np || !dpu_cap || !hw_caps_info) {
		DPU_ERROR("invalid parameters, %pK, %pK, %pK\n", np, dpu_cap, hw_caps_info);
		return -EINVAL;
	}

	type = hw_caps_info->type;

	if (!np || !dpu_cap) {
		DPU_ERROR("invalid parameters, %pK, %pK\n", np, dpu_cap);
		return -EINVAL;
	}

	prop_data = kcalloc(PRE_HWBLUR_PROP_MAX, sizeof(*prop_data), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prop_data))
		return -ENOMEM;

	ret = dpu_parse_dt_nodes(np, pre_hwblur_nodes, PRE_HWBLUR_PROP_MAX, prop_data);
	if (ret) {
		DPU_ERROR("failed to parse pre hwblur nodes %d\n", ret);
		goto error;
	}

	ret = dpu_parse_alloc_hw_common(prop_data, PRE_HWBLUR_OFFSET, dpu_cap, hw_caps_info);
	if (ret)
		goto error;

	prop_count = prop_data[PRE_HWBLUR_OFFSET].counts;

	for (i = 0; i < prop_count; i++) {
		base = &dpu_cap->hw_base[type][i];
		base->id = prop_data[PRE_HWBLUR_BOUND_RCH].value[i];
		base->addr = prop_data[PRE_HWBLUR_OFFSET].value[i];
		base->len = prop_data[PRE_HWBLUR_LEN].value[i];
		snprintf(base->name, MAX_NAME_LEN, "rch%d-hwblur", base->id);

		DPU_DEBUG("name: %s, id: %d, addr: 0x%08x, len: %d, features: 0x%lx\n",
				base->name, base->id, base->addr, base->len, base->features);
	}
	dpu_cap->blk_num[type] = prop_count;

error:
	kfree(prop_data);
	return ret;
}

int dpu_parse_post_gce(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info)
{
	struct dpu_hw_base *base;
	struct prop_data *prop_data;
	enum dpu_blk_type type;
	u32 prop_count = 0;
	int i;
	int ret;

	if (!np || !dpu_cap || !hw_caps_info) {
		DPU_ERROR("invalid parameters, %pK, %pK, %pK\n", np, dpu_cap, hw_caps_info);
		return -EINVAL;
	}

	type = hw_caps_info->type;

	prop_data = kcalloc(POST_GCE_PROP_MAX, sizeof(*prop_data), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prop_data))
		return -ENOMEM;

	ret = dpu_parse_dt_nodes(np, post_gce_nodes,
			POST_GCE_PROP_MAX, prop_data);
	if (ret) {
		DPU_ERROR("failed to parse post gce nodes %d\n", ret);
		goto error;
	}

	ret = dpu_parse_alloc_hw_common(prop_data, POST_GCE_OFFSET, dpu_cap, hw_caps_info);
	if (ret)
		goto error;

	prop_count = prop_data[POST_GCE_OFFSET].counts;

	for (i = 0; i < prop_count; i++) {
		base = &dpu_cap->hw_base[type][i];

		base->id = prop_data[POST_GCE_BOUND_MIXER].value[i];
		base->addr = prop_data[POST_GCE_OFFSET].value[i];
		base->len = prop_data[POST_GCE_LEN].value[i];
		snprintf(base->name, MAX_NAME_LEN, "mixer%d-gce", base->id);

		DPU_DEBUG("name: %s, id: %d, addr: 0x%08x, len: %d\n",
				base->name, base->id, base->addr, base->len);
	}

	dpu_cap->blk_num[type] = prop_count;

error:
	kfree(prop_data);
	return ret;
}

int dpu_parse_post_lm(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info)
{
	struct dpu_hw_base *base;
	struct prop_data *prop_data;
	enum dpu_blk_type type;
	u32 prop_count = 0;
	int i;
	int ret;

	if (!np || !dpu_cap || !hw_caps_info) {
		DPU_ERROR("invalid parameters, %pK, %pK, %pK\n", np, dpu_cap, hw_caps_info);
		return -EINVAL;
	}

	type = hw_caps_info->type;

	prop_data = kcalloc(POST_LM_PROP_MAX, sizeof(*prop_data), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prop_data))
		return -ENOMEM;

	ret = dpu_parse_dt_nodes(np, post_lm_nodes,
			POST_LM_PROP_MAX, prop_data);
	if (ret) {
		DPU_ERROR("failed to parse post lm nodes %d\n", ret);
		goto error;
	}

	ret = dpu_parse_alloc_hw_common(prop_data, POST_LM_OFFSET, dpu_cap, hw_caps_info);
	if (ret)
		goto error;

	prop_count = prop_data[POST_LM_OFFSET].counts;

	for (i = 0; i < prop_count; i++) {
		base = &dpu_cap->hw_base[type][i];

		base->id = prop_data[POST_LM_BOUND_MIXER].value[i];
		base->addr = prop_data[POST_LM_OFFSET].value[i];
		base->len = prop_data[POST_LM_LEN].value[i];
		snprintf(base->name, MAX_NAME_LEN, "mixer%d-lm", base->id);

		DPU_DEBUG("name: %s, id: %d, addr: 0x%08x, len: %d\n",
				base->name, base->id, base->addr, base->len);
	}

	dpu_cap->blk_num[type] = prop_count;

error:
	kfree(prop_data);
	return ret;
}

int dpu_parse_post_cm(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info)
{
	struct dpu_hw_base *base;
	struct prop_data *prop_data;
	enum dpu_blk_type type;
	u32 prop_count = 0;
	int i;
	int ret;

	if (!np || !dpu_cap || !hw_caps_info) {
		DPU_ERROR("invalid parameters, %pK, %pK, %pK\n", np, dpu_cap, hw_caps_info);
		return -EINVAL;
	}

	type = hw_caps_info->type;

	prop_data = kcalloc(POST_CM_PROP_MAX, sizeof(*prop_data), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prop_data))
		return -ENOMEM;

	ret = dpu_parse_dt_nodes(np, post_cm_nodes,
			POST_CM_PROP_MAX, prop_data);
	if (ret) {
		DPU_ERROR("failed to parse post cm nodes %d\n", ret);
		goto error;
	}

	ret = dpu_parse_alloc_hw_common(prop_data, POST_CM_OFFSET, dpu_cap, hw_caps_info);
	if (ret)
		goto error;

	prop_count = prop_data[POST_CM_OFFSET].counts;

	for (i = 0; i < prop_count; i++) {
		base = &dpu_cap->hw_base[type][i];

		base->id = prop_data[POST_CM_BOUND_MIXER].value[i];
		base->addr = prop_data[POST_CM_OFFSET].value[i];
		base->len = prop_data[POST_CM_LEN].value[i];
		snprintf(base->name, MAX_NAME_LEN, "mixer%d-cm", base->id);

		DPU_DEBUG("name: %s, id: %d, addr: 0x%08x, len: %d\n",
				base->name, base->id, base->addr, base->len);
	}

	dpu_cap->blk_num[type] = prop_count;

error:
	kfree(prop_data);
	return ret;
}

int dpu_parse_post_de(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info)
{
	struct dpu_hw_base *base;
	struct prop_data *prop_data;
	enum dpu_blk_type type;
	u32 prop_count = 0;
	int i;
	int ret;

	if (!np || !dpu_cap || !hw_caps_info) {
		DPU_ERROR("invalid parameters, %pK, %pK, %pK\n", np, dpu_cap, hw_caps_info);
		return -EINVAL;
	}

	type = hw_caps_info->type;

	prop_data = kcalloc(POST_DE_PROP_MAX, sizeof(*prop_data), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prop_data))
		return -ENOMEM;

	ret = dpu_parse_dt_nodes(np, post_de_nodes,
			POST_DE_PROP_MAX, prop_data);
	if (ret) {
		DPU_ERROR("failed to parse post_de nodes %d\n", ret);
		goto error;
	}

	ret = dpu_parse_alloc_hw_common(prop_data, POST_DE_OFFSET, dpu_cap, hw_caps_info);
	if (ret)
		goto error;

	prop_count = prop_data[POST_DE_OFFSET].counts;

	for (i = 0; i < prop_count; i++) {
		base = &dpu_cap->hw_base[type][i];

		base->addr = prop_data[POST_DE_OFFSET].value[i];
		base->len = prop_data[POST_DE_LEN].value[i];
		base->id = prop_data[POST_DE_BOUND_MIXER].value[i];
		snprintf(base->name, MAX_NAME_LEN, "mixer%d-de", base->id);

		DPU_DEBUG("name: %s, id: %d, addr: 0x%08x, len: %d\n",
				base->name, base->id, base->addr, base->len);
	}

	dpu_cap->blk_num[type] = prop_count;

error:
	kfree(prop_data);
	return ret;
}

int dpu_parse_post_color_matrix(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info)
{
	struct dpu_hw_base *base;
	struct prop_data *prop_data;
	enum dpu_blk_type type;
	u32 prop_count = 0;
	int i;
	int ret;

	if (!np || !dpu_cap || !hw_caps_info) {
		DPU_ERROR("invalid parameters, %pK, %pK, %pK\n", np, dpu_cap, hw_caps_info);
		return -EINVAL;
	}

	type = hw_caps_info->type;

	prop_data = kcalloc(POST_COLOR_MATRIX_PROP_MAX, sizeof(*prop_data), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prop_data))
		return -ENOMEM;

	ret = dpu_parse_dt_nodes(np, post_color_matrix_nodes,
			POST_COLOR_MATRIX_PROP_MAX, prop_data);
	if (ret) {
		DPU_ERROR("failed to parse post_colormatrix nodes %d\n", ret);
		goto error;
	}

	ret = dpu_parse_alloc_hw_common(prop_data, POST_COLOR_MATRIX_OFFSET, dpu_cap, hw_caps_info);
	if (ret)
		goto error;

	prop_count = prop_data[POST_COLOR_MATRIX_OFFSET].counts;

	for (i = 0; i < prop_count; i++) {
		base = &dpu_cap->hw_base[type][i];

		base->addr = prop_data[POST_COLOR_MATRIX_OFFSET].value[i];
		base->len = prop_data[POST_COLOR_MATRIX_LEN].value[i];
		base->id = prop_data[POST_COLOR_MATRIX_BOUND_MIXER].value[i];
		snprintf(base->name, MAX_NAME_LEN, "mixer%d-colormatrix", base->id);

		DPU_DEBUG("name: %s, id: %d, addr: 0x%08x, len: %d\n",
				base->name, base->id, base->addr, base->len);
	}

	dpu_cap->blk_num[type] = prop_count;

error:
	kfree(prop_data);
	return ret;
}

int dpu_parse_post_lpus(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info)
{
	struct dpu_hw_base *base;
	struct prop_data *prop_data;
	enum dpu_blk_type type;
	u32 prop_count = 0;
	int i;
	int ret;

	if (!np || !dpu_cap || !hw_caps_info) {
		DPU_ERROR("invalid parameters, %pK, %pK, %pK\n", np, dpu_cap, hw_caps_info);
		return -EINVAL;
	}

	type = hw_caps_info->type;

	prop_data = kcalloc(POST_LPUS_PROP_MAX, sizeof(*prop_data), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prop_data))
		return -ENOMEM;

	ret = dpu_parse_dt_nodes(np, post_lpus_nodes,
			POST_LPUS_PROP_MAX, prop_data);
	if (ret) {
		DPU_ERROR("failed to parse post_lpus nodes %d\n", ret);
		goto error;
	}

	ret = dpu_parse_alloc_hw_common(prop_data, POST_LPUS_OFFSET, dpu_cap, hw_caps_info);
	if (ret)
		goto error;

	prop_count = prop_data[POST_LPUS_OFFSET].counts;

	for (i = 0; i < prop_count; i++) {
		base = &dpu_cap->hw_base[type][i];

		base->addr = prop_data[POST_LPUS_OFFSET].value[i];
		base->len = prop_data[POST_LPUS_LEN].value[i];
		base->id = prop_data[POST_LPUS_BOUND_MIXER].value[i];
		snprintf(base->name, MAX_NAME_LEN, "mixer%d-lpus", base->id);

		DPU_DEBUG("name: %s, id: %d, addr: 0x%08x, len: %d\n",
				base->name, base->id, base->addr, base->len);
	}

	dpu_cap->blk_num[type] = prop_count;

error:
	kfree(prop_data);
	return ret;
}

int dpu_parse_post_spr(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info)
{
	struct dpu_hw_base *base;
	struct prop_data *prop_data;
	enum dpu_blk_type type;
	u32 prop_count = 0;
	int i;
	int ret;

	if (!np || !dpu_cap || !hw_caps_info) {
		DPU_ERROR("invalid parameters, %pK, %pK, %pK\n", np, dpu_cap, hw_caps_info);
		return -EINVAL;
	}

	type = hw_caps_info->type;

	prop_data = kcalloc(POST_SPR_PROP_MAX, sizeof(*prop_data), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prop_data))
		return -ENOMEM;

	ret = dpu_parse_dt_nodes(np, post_spr_nodes,
			POST_SPR_PROP_MAX, prop_data);
	if (ret) {
		DPU_ERROR("failed to parse post_spr nodes %d\n", ret);
		goto error;
	}

	ret = dpu_parse_alloc_hw_common(prop_data, POST_SPR_OFFSET, dpu_cap, hw_caps_info);
	if (ret)
		goto error;

	prop_count = prop_data[POST_SPR_OFFSET].counts;

	for (i = 0; i < prop_count; i++) {
		base = &dpu_cap->hw_base[type][i];

		base->addr = prop_data[POST_SPR_OFFSET].value[i];
		base->len = prop_data[POST_SPR_LEN].value[i];
		base->id = prop_data[POST_SPR_BOUND_MIXER].value[i];
		snprintf(base->name, MAX_NAME_LEN, "mixer%d-spr", base->id);

		DPU_DEBUG("name: %s, id: %d, addr: 0x%08x, len: %d\n",
				base->name, base->id, base->addr, base->len);
	}

	dpu_cap->blk_num[type] = prop_count;

error:
	kfree(prop_data);
	return ret;
}

int dpu_parse_post_demura(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info)
{
	struct dpu_hw_base *base;
	struct prop_data *prop_data;
	enum dpu_blk_type type;
	u32 prop_count = 0;
	int i;
	int ret;

	if (!np || !dpu_cap || !hw_caps_info) {
		DPU_ERROR("invalid parameters, %pK, %pK, %pK\n", np, dpu_cap, hw_caps_info);
		return -EINVAL;
	}

	type = hw_caps_info->type;

	prop_data = kcalloc(POST_DEMURA_PROP_MAX, sizeof(*prop_data), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prop_data))
		return -ENOMEM;

	ret = dpu_parse_dt_nodes(np, post_demura_nodes,
			POST_DEMURA_PROP_MAX, prop_data);
	if (ret) {
		DPU_ERROR("failed to parse post_demura nodes %d\n", ret);
		goto error;
	}

	ret = dpu_parse_alloc_hw_common(prop_data, POST_DEMURA_OFFSET, dpu_cap, hw_caps_info);
	if (ret)
		goto error;

	prop_count = prop_data[POST_DEMURA_OFFSET].counts;

	for (i = 0; i < prop_count; i++) {
		base = &dpu_cap->hw_base[type][i];

		base->addr = prop_data[POST_DEMURA_OFFSET].value[i];
		base->len = prop_data[POST_DEMURA_LEN].value[i];
		base->id = prop_data[POST_DEMURA_BOUND_MIXER].value[i];
		snprintf(base->name, MAX_NAME_LEN, "mixer%d-demura", base->id);

		DPU_DEBUG("name: %s, id: %d, addr: 0x%08x, len: %d\n",
				base->name, base->id, base->addr, base->len);
	}

	dpu_cap->blk_num[type] = prop_count;

error:
	kfree(prop_data);
	return ret;
}

int dpu_parse_post_demura_dcmp(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info)
{
	struct dpu_hw_base *base;
	struct prop_data *prop_data;
	enum dpu_blk_type type;
	u32 prop_count = 0;
	int i;
	int ret;

	if (!np || !dpu_cap || !hw_caps_info) {
		DPU_ERROR("invalid parameters, %pK, %pK, %pK\n", np, dpu_cap, hw_caps_info);
		return -EINVAL;
	}

	type = hw_caps_info->type;

	prop_data = kcalloc(POST_DEMURA_DCMP_PROP_MAX, sizeof(*prop_data), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prop_data))
		return -ENOMEM;

	ret = dpu_parse_dt_nodes(np, post_demura_dcmp_nodes,
			POST_DEMURA_DCMP_PROP_MAX, prop_data);
	if (ret) {
		DPU_ERROR("failed to parse post_demura_dcmp nodes %d\n", ret);
		goto error;
	}

	ret = dpu_parse_alloc_hw_common(prop_data, POST_DEMURA_DCMP_OFFSET, dpu_cap, hw_caps_info);
	if (ret)
		goto error;

	prop_count = prop_data[POST_DEMURA_DCMP_OFFSET].counts;

	for (i = 0; i < prop_count; i++) {
		base = &dpu_cap->hw_base[type][i];

		base->addr = prop_data[POST_DEMURA_DCMP_OFFSET].value[i];
		base->len = prop_data[POST_DEMURA_DCMP_LEN].value[i];
		base->id = prop_data[POST_DEMURA_DCMP_BOUND_MIXER].value[i];
		snprintf(base->name, MAX_NAME_LEN, "mixer%d-demura-dcmp", base->id);

		DPU_DEBUG("name: %s, id: %d, addr: 0x%08x, len: %d\n",
				base->name, base->id, base->addr, base->len);
	}

	dpu_cap->blk_num[type] = prop_count;

error:
	kfree(prop_data);
	return ret;
}

int dpu_parse_post_deburnin(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info)
{
	struct dpu_hw_base *base;
	struct prop_data *prop_data;
	enum dpu_blk_type type;
	u32 prop_count = 0;
	int i;
	int ret;

	if (!np || !dpu_cap || !hw_caps_info) {
		DPU_ERROR("invalid parameters, %pK, %pK, %pK\n", np, dpu_cap, hw_caps_info);
		return -EINVAL;
	}

	type = hw_caps_info->type;

	prop_data = kcalloc(POST_DEBURIN_PROP_MAX, sizeof(*prop_data), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prop_data))
		return -ENOMEM;

	ret = dpu_parse_dt_nodes(np, post_deburnin_nodes,
			POST_DEBURIN_PROP_MAX, prop_data);
	if (ret) {
		DPU_ERROR("failed to parse post_deburnin nodes %d\n", ret);
		goto error;
	}

	ret = dpu_parse_alloc_hw_common(prop_data, POST_DEBURIN_OFFSET, dpu_cap, hw_caps_info);
	if (ret)
		goto error;

	prop_count = prop_data[POST_DEBURIN_OFFSET].counts;

	for (i = 0; i < prop_count; i++) {
		base = &dpu_cap->hw_base[type][i];

		base->addr = prop_data[POST_DEBURIN_OFFSET].value[i];
		base->len = prop_data[POST_DEBURIN_LEN].value[i];
		base->id = prop_data[POST_DEBURIN_BOUND_MIXER].value[i];
		snprintf(base->name, MAX_NAME_LEN, "mixer%d-deburnin", base->id);

		DPU_DEBUG("name: %s, id: %d, addr: 0x%08x, len: %d\n",
				base->name, base->id, base->addr, base->len);
	}

	dpu_cap->blk_num[type] = prop_count;

error:
	kfree(prop_data);
	return ret;
}

int dpu_parse_post_deburnin_dcmp(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info)
{
	struct dpu_hw_base *base;
	struct prop_data *prop_data;
	enum dpu_blk_type type;
	u32 prop_count = 0;
	int i;
	int ret;

	if (!np || !dpu_cap || !hw_caps_info) {
		DPU_ERROR("invalid parameters, %pK, %pK, %pK\n", np, dpu_cap, hw_caps_info);
		return -EINVAL;
	}

	type = hw_caps_info->type;

	prop_data = kcalloc(POST_DEBURIN_DCMP_PROP_MAX, sizeof(*prop_data), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prop_data))
		return -ENOMEM;

	ret = dpu_parse_dt_nodes(np, post_deburnin_dcmp_nodes,
			POST_DEBURIN_DCMP_PROP_MAX, prop_data);
	if (ret) {
		DPU_ERROR("failed to parse post_deburnin_dcmp nodes %d\n", ret);
		goto error;
	}

	ret = dpu_parse_alloc_hw_common(prop_data, POST_DEBURIN_DCMP_OFFSET, dpu_cap, hw_caps_info);
	if (ret)
		goto error;

	prop_count = prop_data[POST_DEBURIN_DCMP_OFFSET].counts;

	for (i = 0; i < prop_count; i++) {
		base = &dpu_cap->hw_base[type][i];

		base->addr = prop_data[POST_DEBURIN_DCMP_OFFSET].value[i];
		base->len = prop_data[POST_DEBURIN_DCMP_LEN].value[i];
		base->id = prop_data[POST_DEBURIN_DCMP_BOUND_MIXER].value[i];
		snprintf(base->name, MAX_NAME_LEN, "mixer%d-deburnin-dcmp", base->id);

		DPU_DEBUG("name: %s, id: %d, addr: 0x%08x, len: %d\n",
				base->name, base->id, base->addr, base->len);
	}

	dpu_cap->blk_num[type] = prop_count;

error:
	kfree(prop_data);
	return ret;
}

int dpu_parse_wb_core(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info)
{
	struct dpu_hw_base *wb_core_base;
	struct prop_data *prop_data;
	enum dpu_blk_type type;
	u32 prop_count = 0;
	u32 offline_id;
	int i;
	int ret;

	if (!np || !dpu_cap || !hw_caps_info) {
		DPU_ERROR("invalid parameters, %pK, %pK, %pK\n", np, dpu_cap, hw_caps_info);
		return -EINVAL;
	}

	type = hw_caps_info->type;

	prop_data = kcalloc(WB_CORE_PROP_MAX, sizeof(*prop_data), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(prop_data))
		return -ENOMEM;

	ret = dpu_parse_dt_nodes(np, wb_core_nodes, WB_CORE_PROP_MAX, prop_data);
	if (ret) {
		DPU_ERROR("failed to parse wb core nodes %d\n", ret);
		goto error;
	}

	ret = dpu_parse_alloc_hw_common(prop_data, WB_CORE_OFFSET, dpu_cap, hw_caps_info);
	if (ret)
		goto error;

	prop_count = prop_data[WB_CORE_OFFSET].counts;

	for (i = 0; i < prop_count; i++) {
		wb_core_base = &dpu_cap->hw_base[type][i];
		offline_id = prop_data[WB_CORE_OFFLINE_ID].value[i];

		if (offline_id == WB_CORE_OFFLINE_MIXER_1) {
			set_bit(WB_CORE_OFFLINE_0, &wb_core_base->features);
		} else if (offline_id == WB_CORE_OFFLINE_MIXER_2) {
			set_bit(WB_CORE_OFFLINE_1, &wb_core_base->features);
		} else if (offline_id == WB_CORE_OFFLINE_MIXER_3) {
			set_bit(WB_CORE_OFFLINE_1, &wb_core_base->features);
		} else {
			DPU_ERROR("unsupported offline id for wb core, %u\n",
					offline_id);
			ret = -EINVAL;
			goto error;
		}

		snprintf(wb_core_base->name, MAX_NAME_LEN, "wb_core_%d", i);
		wb_core_base->id = i;
		wb_core_base->addr = prop_data[WB_CORE_OFFSET].value[i];
		wb_core_base->len = prop_data[WB_CORE_LEN].value[i];

		DPU_DEBUG("name: %s, id: %d, addr: %x, len: %x, feature %lx\n",
				wb_core_base->name,
				wb_core_base->id,
				wb_core_base->addr,
				wb_core_base->len,
				wb_core_base->features);
	}

	dpu_cap->blk_num[type] = prop_count;

error:
	kfree(prop_data);
	return ret;
}

int dpu_cap_init(struct drm_device *dev,
		struct dpu_cap *dpu_cap)
{
	struct platform_device *pdev;
	struct device_node *np;
	enum dpu_blk_type type;
	int i, ret;
	int blk_num;

	if (!dev || !dpu_cap) {
		DPU_ERROR("invalid parameters: %pK, %pK\n", dev, dpu_cap);
		return -EINVAL;
	}

	pdev = to_platform_device(dev->dev);
	np = pdev->dev.of_node;

	ret = dpu_parse_base_iomem(pdev, &dpu_cap->dpu_mem);
	if (ret) {
		DPU_ERROR("failed to init dpu iomem\n");
		return ret;
	}

	for (i = 0; i < g_dpu_hw_caps_info_size; i++) {
		type = g_dpu_hw_caps_info[i].type;
		blk_num = g_dpu_hw_caps_info[i].blk_num;

		DPU_DEBUG("Parsing block index %d, type %s", i, _blk_type_to_str(type));

		if (g_dpu_hw_caps_info[i].parse_func) {
			ret = g_dpu_hw_caps_info[i].parse_func(np, dpu_cap, &g_dpu_hw_caps_info[i]);
			if (ret) {
				DPU_ERROR("failed to parse %s\n",
						_blk_type_to_str(type));
				return ret;
			}
		} else {
			DPU_ERROR("why hw blk %s parse func is NULL\n",
					_blk_type_to_str(type));
		}
	}

	return 0;
}

void dpu_cap_deinit(struct dpu_cap *dpu_cap)
{
	int i;

	if (!dpu_cap) {
		DPU_ERROR("invalid parameters\n");
		return;
	}

	for (i = 0; i < BLK_MAX; i++) {
		if (dpu_cap->blk_num[i] > 0) {
			kfree(dpu_cap->hw_base[i]);
			dpu_cap->blk_num[i] = 0;
			dpu_cap->hw_base[i] = NULL;
		}
	}
}
