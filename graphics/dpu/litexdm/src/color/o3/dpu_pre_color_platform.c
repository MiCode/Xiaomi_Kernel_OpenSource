#include "dpu_log.h"
#include "dpu_format.h"
#include "dpu_res_mgr.h"
#include "dpu_color_internal.h"
#include "dpu_pre_color_platform.h"

/* define prepq-> module cfg object, fill and pass it to lowlevel */
struct prepq_module_payload {
	enum dpu_plane_color_features feature;
	void *data;
	uint32_t len;

	bool is_int_value;
	uint32_t value; /* enable */
};

/* update this global payload array in
 * dpu_pre_color_cfg and color_prepq_update_cfg
 */
static struct prepq_module_payload g_prepq_payload_array[] = {
	[PLANE_COLOR_SCALER_EN] = {PLANE_COLOR_SCALER_EN, NULL, 0, true, 0}, /* default disable */
	[PLANE_COLOR_SCALER] = {PLANE_COLOR_SCALER, NULL, sizeof(struct dpu_2d_scaler_cfg_v1), false, 0},
	[PLANE_COLOR_PREALPHA_EN] = {PLANE_COLOR_PREALPHA_EN, NULL, 0, true, 0},
	[PLANE_COLOR_NON_PREALPHA_EN] = {PLANE_COLOR_NON_PREALPHA_EN, NULL, 0, true, 0},
	[PLANE_COLOR_NON_PREALPHA] = {PLANE_COLOR_NON_PREALPHA, NULL, 0, false, 0},
	[PLANE_COLOR_R2Y_EN] = {PLANE_COLOR_R2Y_EN, NULL, 0, true, 0},
	[PLANE_COLOR_R2Y] = {PLANE_COLOR_R2Y, NULL, sizeof(struct dpu_csc_matrix_cfg), false, 0},
	[PLANE_COLOR_Y2R_EN] = {PLANE_COLOR_Y2R_EN, NULL, 0, true, 0},
	[PLANE_COLOR_Y2R] = {PLANE_COLOR_Y2R, NULL, sizeof(struct dpu_csc_matrix_cfg), false, 0},
	[PLANE_COLOR_ALPHA_EN] = {PLANE_COLOR_ALPHA_EN, NULL, 0, true, 0},
	[PLANE_COLOR_TM_EN] = {PLANE_COLOR_TM_EN, NULL, 0, true, 0},
	[PLANE_COLOR_TM] = {PLANE_COLOR_TM, NULL, sizeof(struct dpu_tm_cfg), false, 0},
	[PLANE_COLOR_LUT3D_EN] = {PLANE_COLOR_LUT3D_EN, NULL, 0, true, 0},
	[PLANE_COLOR_LUT3D] = {PLANE_COLOR_LUT3D, NULL, sizeof(struct dpu_lut_3d_cfg_v1), false, 0},
	[PLANE_COLOR_HIST_READ_MODE] = {PLANE_COLOR_HIST_READ_MODE, NULL, 0, true, 0},
	[PLANE_COLOR_HIST] = {PLANE_COLOR_HIST, NULL, sizeof(struct dpu_hist_cfg), false, 0},

	[PLANE_COLOR_DE_EN] = {PLANE_COLOR_DE_EN, NULL, 0, true, 0},
	[PLANE_COLOR_DE] = {PLANE_COLOR_DE, NULL, sizeof(struct dpu_de_cfg), false, 0},
	[PLANE_COLOR_SCALER_1D_8X8_EN] = {PLANE_COLOR_SCALER_1D_8X8_EN, NULL, 0, true, 0},
	[PLANE_COLOR_SCALER_1D_8X8] = {PLANE_COLOR_SCALER_1D_8X8, NULL, sizeof(struct dpu_1d_scaler_8x8_cfg), false, 0},
	[PLANE_COLOR_LTM_EN] = {PLANE_COLOR_LTM_EN, NULL, 0, true, 0},
	[PLANE_COLOR_LTM] = {PLANE_COLOR_LTM, NULL, sizeof(struct dpu_ltm_cfg), false, 0},
	[PLANE_COLOR_CM_LITE_EN] = {PLANE_COLOR_CM_LITE_EN, NULL, 0, true, 0},
	[PLANE_COLOR_CM_LITE] = {PLANE_COLOR_CM_LITE, NULL, sizeof(struct dpu_cm_lite_cfg), false, 0},
};
static struct plane_color *g_plane_color;

#define GET_BLK(prepq, type, idx, field, to_func, msg) \
	do { \
		struct dpu_hw_blk *blk = get_hw_blk(type, idx); \
		dpu_check_and_no_retval(!blk, "get dpu_hw_blk failed\n"); \
		prepq->field = to_func(blk); \
		dpu_check_and_no_retval(!prepq->field, msg); \
	} while (0)

#define COMMIT_FEATURE(func, data_idx, en_idx) \
	do { \
		hw_cfg.data = g_prepq_payload_array[data_idx].data; \
		hw_cfg.len = g_prepq_payload_array[data_idx].len; \
		hw_cfg.value = g_prepq_payload_array[en_idx].value; \
		func(g_plane_color, &hw_cfg); \
	} while (0)

static void color_prepq_update_cfg(layer_color_t *color)
{
	/* if layer color enabled, will update payload array first before commit */
	g_prepq_payload_array[PLANE_COLOR_PREALPHA_EN].value = color->pre_alpha_en;
	g_prepq_payload_array[PLANE_COLOR_NON_PREALPHA_EN].value = color->non_pre_alpha_en;

	g_prepq_payload_array[PLANE_COLOR_R2Y_EN].value = color->r2y.enable;
	g_prepq_payload_array[PLANE_COLOR_R2Y].data = &color->r2y;
	g_prepq_payload_array[PLANE_COLOR_Y2R_EN].value = color->y2r.enable;
	g_prepq_payload_array[PLANE_COLOR_Y2R].data = &color->y2r;
	g_prepq_payload_array[PLANE_COLOR_SCALER_EN].value = color->scaler_v1.enable;
	g_prepq_payload_array[PLANE_COLOR_SCALER].data = &color->scaler_v1;
	g_prepq_payload_array[PLANE_COLOR_TM_EN].value = color->tm.enable;
	g_prepq_payload_array[PLANE_COLOR_TM].data = &color->tm;
	g_prepq_payload_array[PLANE_COLOR_LUT3D_EN].value = color->lut3d_v1.enable;
	g_prepq_payload_array[PLANE_COLOR_LUT3D].data = &color->lut3d_v1;
	g_prepq_payload_array[PLANE_COLOR_HIST_READ_MODE].value = color->hist.enable;
	g_prepq_payload_array[PLANE_COLOR_HIST].data = &color->hist;

	g_prepq_payload_array[PLANE_COLOR_DE_EN].value = color->de.enable;
	g_prepq_payload_array[PLANE_COLOR_DE].data = &color->de;
	g_prepq_payload_array[PLANE_COLOR_SCALER_1D_8X8_EN].value = color->scl1d_8x8.enable;
	g_prepq_payload_array[PLANE_COLOR_SCALER_1D_8X8].data = &color->scl1d_8x8;
	g_prepq_payload_array[PLANE_COLOR_LTM_EN].value = color->ltm.enable;
	g_prepq_payload_array[PLANE_COLOR_LTM].data = &color->ltm;
	g_prepq_payload_array[PLANE_COLOR_CM_LITE_EN].value = color->cmlite.enable;
	g_prepq_payload_array[PLANE_COLOR_CM_LITE].data = &color->cmlite;
}

static void prepq_hw_blk_resource_get(struct plane_color *prepq,
	disp_layer_t *layer)
{
	DPU_DEBUG("+\n");

	GET_BLK(prepq, BLK_PREPIPE_TOP, layer->chn_idx, hw_prepipe_top,
		to_dpu_hw_prepipe_top, "get dpu_hw_prepipe_top failed\n");
	GET_BLK(prepq, BLK_TM, layer->chn_idx, hw_tm, to_dpu_hw_tm,
		"get hw_tm failed\n");

	if (layer->dma_id == RCH_V_1) {
		GET_BLK(prepq, BLK_PRE_SCALER_1D, layer->dma_id, hw_scaler_1d,
			to_dpu_hw_pre_scaler_1d, "get hw_scaler_1d failed\n");
	}

	if (layer->dma_id == RCH_V_0 || layer->dma_id == RCH_V_2 ||
		layer->dma_id == RCH_V_3) {
		GET_BLK(prepq, BLK_PRE_SCALER_1D, layer->dma_id, hw_scaler_1d,
			to_dpu_hw_pre_scaler_1d, "get hw_scaler_1d failed\n");
		GET_BLK(prepq, BLK_PRE_SCALER, layer->dma_id, hw_scaler,
			to_dpu_hw_pre_scaler, "get hw_scaler failed\n");
	}

	if (layer->dma_id == RCH_V_0 || layer->dma_id == RCH_V_2) {
		GET_BLK(prepq, BLK_PRE_DE, layer->dma_id, hw_de,
			to_dpu_hw_pre_de, "get hw_pre_de failed\n");
		GET_BLK(prepq, BLK_PRE_CMLITE, layer->dma_id, hw_cmlite,
			to_dpu_hw_pre_cmlite, "get hw_cmlite failed\n");
		GET_BLK(prepq, BLK_PRE_3DLUT, layer->dma_id, hw_3dlut,
			to_dpu_hw_pre_3dlut, "get hw_3dlut failed\n");
	}

	if (layer->dma_id == RCH_V_2) {
		GET_BLK(prepq, BLK_PRE_LTM, RCH_V_2, hw_ltm,
			to_dpu_hw_pre_ltm, "get hw_ltm failed\n");
	}

	DPU_DEBUG("-\n");
	return;
}

static void color_prepq_commit_feature(void)
{
	struct prepq_hw_cfg hw_cfg;

	dpu_mem_set(&hw_cfg, 0, sizeof(hw_cfg));

	hw_cfg.value = g_prepq_payload_array[PLANE_COLOR_PREALPHA_EN].value;
	dpu_pre_alpha_commit(g_plane_color, &hw_cfg);
	COMMIT_FEATURE(dpu_pre_r2y_commit, PLANE_COLOR_R2Y, PLANE_COLOR_R2Y_EN);
	COMMIT_FEATURE(dpu_pre_scaler_commit, PLANE_COLOR_SCALER, PLANE_COLOR_SCALER_EN);
	COMMIT_FEATURE(dpu_pre_y2r_commit, PLANE_COLOR_Y2R, PLANE_COLOR_Y2R_EN);
	// COMMIT_FEATURE(dpu_pre_alpha_commit, PLANE_COLOR_PREALPHA, PLANE_COLOR_PREALPHA_EN);
	COMMIT_FEATURE(dpu_non_pre_alpha_commit, PLANE_COLOR_NON_PREALPHA, PLANE_COLOR_NON_PREALPHA_EN);
	COMMIT_FEATURE(dpu_tm_commit, PLANE_COLOR_TM, PLANE_COLOR_TM_EN);
	COMMIT_FEATURE(dpu_pre_3dlut_commit, PLANE_COLOR_LUT3D, PLANE_COLOR_LUT3D_EN);

	COMMIT_FEATURE(dpu_pre_de_commit, PLANE_COLOR_DE, PLANE_COLOR_DE_EN);
	COMMIT_FEATURE(dpu_pre_scaler_1d_commit, PLANE_COLOR_SCALER_1D_8X8, PLANE_COLOR_SCALER_1D_8X8_EN);
	COMMIT_FEATURE(dpu_pre_ltm_commit, PLANE_COLOR_LTM, PLANE_COLOR_LTM_EN);
	COMMIT_FEATURE(dpu_pre_cm_lite_commit, PLANE_COLOR_CM_LITE, PLANE_COLOR_CM_LITE_EN);

	dpu_prepq_top_enable(g_plane_color);
}

int dpu_pre_color_commit(disp_layer_t *layer)
{
	dpu_check_and_return(!layer, -1, "layer is null\n");

	DPU_DEBUG("+\n");
	if (!layer->prepq_enable)
		return 0;

	dpu_check_and_return(!layer->layer_color, -1, "layer->layer_color is null\n");

	g_plane_color = dpu_mem_alloc(sizeof(*g_plane_color));
	dpu_check_and_return(!g_plane_color, -1, "g_plane_color is null\n");

	prepq_hw_blk_resource_get(g_plane_color, layer);

	color_prepq_update_cfg(layer->layer_color);
	color_prepq_commit_feature();

	dpu_mem_free(g_plane_color);

	DPU_DEBUG("-\n");
	return 0;
}