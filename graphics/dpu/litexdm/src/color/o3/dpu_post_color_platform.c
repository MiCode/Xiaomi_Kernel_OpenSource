#include "litexdm.h"
#include "dpu_log.h"
#include "dpu_format.h"
#include "dpu_res_mgr.h"
#include "dpu_comp_mgr.h"
#include "dpu_post_color_platform.h"
#include "dpu_hw_base_ops.h"

/* define postpq module cfg object, fill and pass it to lowlevel */
struct postpq_module_payload {
	enum dpu_crtc_postpq_features feature;
	void *data;
	uint32_t len;

	bool is_int_value;
	uint32_t value;
};

postpq_feature_commit_func_t postpq_feature_commit_func[DPU_CRTC_POSTPQ_FEATURE_MAX];
postpq_module_flush_func_t postpq_module_flush_func[POSTPQ_MODULE_MAX];
postpq_module_init_func_t postpq_module_init_func[POSTPQ_MODULE_MAX];

/* update this global payload struct in
 * dpu_mixer_color_postpq_init and color_postpq_update_cfg
 */
struct postpq_module_payload g_postpq_payload_array[] = {
	[DPU_CRTC_POSTPQ_LTM_EN] = {DPU_CRTC_POSTPQ_LTM_EN, NULL, 0, true, 0}, /* default disable */
	[DPU_CRTC_POSTPQ_LTM] = {DPU_CRTC_POSTPQ_LTM, NULL, sizeof(struct dpu_ltm_cfg), false, 0},
	[DPU_CRTC_POSTPQ_R2Y_EN] = {DPU_CRTC_POSTPQ_R2Y_EN, NULL, 0, true, 0},
	[DPU_CRTC_POSTPQ_R2Y] = {DPU_CRTC_POSTPQ_R2Y, NULL, sizeof(struct dpu_csc_matrix_cfg), false, 0},
	[DPU_CRTC_POSTPQ_SCALER_EN] = {DPU_CRTC_POSTPQ_SCALER_EN, NULL, 0, true, 0},
	[DPU_CRTC_POSTPQ_SCALER] = {DPU_CRTC_POSTPQ_SCALER, NULL, sizeof(struct dpu_2d_scaler_cfg_v1), false, 0},
	[DPU_CRTC_POSTPQ_DITHER_LITE_EN] = {DPU_CRTC_POSTPQ_DITHER_LITE_EN, NULL, 0, true, 0},
	[DPU_CRTC_POSTPQ_Y2R_EN] = {DPU_CRTC_POSTPQ_Y2R_EN, NULL, 0, true, 0},
	[DPU_CRTC_POSTPQ_Y2R] = {DPU_CRTC_POSTPQ_Y2R, NULL, sizeof(struct dpu_csc_matrix_cfg), false, 0},
	[DPU_CRTC_POSTPQ_MUL_MATRIX_EN] = {DPU_CRTC_POSTPQ_MUL_MATRIX_EN, NULL, 0, true, 0},
	[DPU_CRTC_POSTPQ_MUL_MATRIX] = {DPU_CRTC_POSTPQ_MUL_MATRIX, NULL, sizeof(struct dpu_post_matrix_3x4_cfg), false, 0},
	[DPU_CRTC_POSTPQ_3DLUT_EN] = {DPU_CRTC_POSTPQ_3DLUT_EN, NULL, 0, true, 0},
	[DPU_CRTC_POSTPQ_3DLUT] = {DPU_CRTC_POSTPQ_3DLUT, NULL, sizeof(struct dpu_lut_3d_cfg_v1), false, 0},
	[DPU_CRTC_POSTPQ_CSC_MATRIX_EN] = {DPU_CRTC_POSTPQ_CSC_MATRIX_EN, NULL, 0, true, 0},
	[DPU_CRTC_POSTPQ_CSC_MATRIX] = {DPU_CRTC_POSTPQ_CSC_MATRIX, NULL, sizeof(struct dpu_post_matrix_3x3_cfg), false, 0},
	[DPU_CRTC_POSTPQ_USR_GAMMA_EN] = {DPU_CRTC_POSTPQ_USR_GAMMA_EN, NULL, 0, true, 0},
	[DPU_CRTC_POSTPQ_USR_GAMMA] = {DPU_CRTC_POSTPQ_USR_GAMMA, NULL, sizeof(struct dpu_gamma_cfg), false, 0},
	[DPU_CRTC_POSTPQ_DITHER_EN] = {DPU_CRTC_POSTPQ_DITHER_EN, NULL, 0, true, 0},
	[DPU_CRTC_POSTPQ_DITHER] = {DPU_CRTC_POSTPQ_DITHER, NULL, sizeof(struct dpu_dither_cfg), false, 0},
	[DPU_CRTC_POSTPQ_HIST_READ_MODE] = {DPU_CRTC_POSTPQ_HIST_READ_MODE, NULL, 0, true, 0},
	[DPU_CRTC_POSTPQ_HIST] = {DPU_CRTC_POSTPQ_HIST, NULL, sizeof(struct dpu_hist_cfg), false, 0},
	[DPU_CRTC_POSTPQ_RC_REGION] = {DPU_CRTC_POSTPQ_RC_REGION, NULL, 0, true, 0},
	[DPU_CRTC_POSTPQ_RC] = {DPU_CRTC_POSTPQ_RC, NULL, sizeof(struct dpu_rc_cfg), false, 0},

	[DPU_CRTC_POSTPQ_COLOR_MATRIX_EN] = {DPU_CRTC_POSTPQ_COLOR_MATRIX_EN, NULL, 0, true, 0},
	[DPU_CRTC_POSTPQ_COLOR_MATRIX] = {DPU_CRTC_POSTPQ_COLOR_MATRIX, NULL, sizeof(struct dpu_color_martix_cfg), false, 0},
	[DPU_CRTC_POSTPQ_SPR_EN] = {DPU_CRTC_POSTPQ_SPR_EN, NULL, 0, true, 0},
	[DPU_CRTC_POSTPQ_SPR] = {DPU_CRTC_POSTPQ_SPR, NULL, sizeof(struct dpu_spr_cfg), false, 0},
	[DPU_CRTC_POSTPQ_DE_EN] = {DPU_CRTC_POSTPQ_DE_EN, NULL, 0, true, 0},
	[DPU_CRTC_POSTPQ_DE] = {DPU_CRTC_POSTPQ_DE, NULL, sizeof(struct dpu_de_cfg), false, 0},
	[DPU_CRTC_POSTPQ_CM_EN] = {DPU_CRTC_POSTPQ_CM_EN, NULL, 0, true, 0},
	[DPU_CRTC_POSTPQ_CM] = {DPU_CRTC_POSTPQ_CM, NULL, sizeof(struct dpu_cm_cfg), false, 0},
	[DPU_CRTC_POSTPQ_LM_EN] = {DPU_CRTC_POSTPQ_LM_EN, NULL, 0, true, 0},
	[DPU_CRTC_POSTPQ_LM] = {DPU_CRTC_POSTPQ_LM, NULL, sizeof(struct dpu_lm_cfg), false, 0},
	[DPU_CRTC_POSTPQ_GCE_EN] = {DPU_CRTC_POSTPQ_GCE_EN, NULL, 0, true, 0},
	[DPU_CRTC_POSTPQ_GCE] = {DPU_CRTC_POSTPQ_GCE, NULL, sizeof(struct dpu_gce_cfg), false, 0},
};

#define UPDATE_CFG(postpq, param_field, data_field, data_idx, en_idx) \
	do { \
		if (postpq->param_field) { \
			g_postpq_payload_array[data_idx].data = &postpq->param_field->data_field; \
			g_postpq_payload_array[data_idx].value = postpq->param_field->enable; \
			g_postpq_payload_array[en_idx].value = postpq->param_field->enable; \
		} \
	} while (0)

void postpq_module_flush_funcs_init(postpq_module_flush_func_t *func)
{
	func[POSTPQ_DPP_GAMMA] = postpq_usr_gamma_flush;
	func[POSTPQ_DPP_3DLUT] = postpq_3dlut_flush;
	func[POSTPQ_TOP] = postpq_top_flush;
	func[POSTPQ_PRE_PROC] = postpq_pre_proc_flush;
	func[POSTPQ_SCALER] = postpq_scaler_flush;
	func[POSTPQ_LM] = postpq_lm_flush;
	func[POSTPQ_GCE] = postpq_gce_flush;
	func[POSTPQ_SPR] = postpq_spr_flush;
	func[POSTPQ_DE] = postpq_de_flush;
	func[POSTPQ_CM] = postpq_cm_flush;
}

void postpq_module_init_funcs_init(postpq_module_init_func_t *func)
{
	func[(POSTPQ_TOP)] = (postpq_top_init);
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
	func[DPU_CRTC_POSTPQ_RC_REGION] = postpq_rc_enable;
	func[DPU_CRTC_POSTPQ_RC] = postpq_rc_commit;
	func[DPU_CRTC_POSTPQ_COLOR_MATRIX_EN] = postpq_color_matrix_enable;
	func[DPU_CRTC_POSTPQ_COLOR_MATRIX] = postpq_color_matrix_commit;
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
}

void postpq_feature_enable(struct composer *comp, struct color_postpq *postpq)
{
	struct dpu_hw_post_pipe_top *hw_post_pipe_top = postpq->hw_post_pipe_top;
	struct dpu_hw_postpq_top *postpq_top = postpq->hw_pq_top;
	struct dpu_hw_postpre_proc *pre_proc = postpq->hw_pre_proc;
	struct postpq_feature_ctrl ctrl_info;

	DPU_DEBUG("+\n");

	ctrl_info.enabled_features = postpq->enabled_features;
	ctrl_info.lp_enable = false;

	if (postpq_top)
		postpq_top->ops.feature_enable(&postpq_top->hw, &ctrl_info);

	if (pre_proc)
		pre_proc->ops.feature_enable(&pre_proc->hw, &ctrl_info);

	if (hw_post_pipe_top) {
		if (postpq->rc && postpq->rc->enable) {
			hw_post_pipe_top->ops.rc_enable(&hw_post_pipe_top->hw,
					comp->pinfo->xres, comp->pinfo->yres, true);
		} else {
			hw_post_pipe_top->ops.rc_enable(&hw_post_pipe_top->hw,
					comp->pinfo->xres, comp->pinfo->yres, false);
		}

		if (postpq->mulmatrix && postpq->mulmatrix->enable) {
			hw_post_pipe_top->ops.mul_matrix_enable(&hw_post_pipe_top->hw, true);
		} else {
			hw_post_pipe_top->ops.mul_matrix_enable(&hw_post_pipe_top->hw, false);
		}

		if (postpq->dither && postpq->dither->enable) {
			hw_post_pipe_top->ops.dither_enable(&hw_post_pipe_top->hw, true);
		} else {
			hw_post_pipe_top->ops.dither_enable(&hw_post_pipe_top->hw, false);
		}

		if (postpq->r2y && postpq->r2y->enable) {
			hw_post_pipe_top->ops.r2y_enable(&hw_post_pipe_top->hw, true);
		} else {
			hw_post_pipe_top->ops.r2y_enable(&hw_post_pipe_top->hw, false);
		}

		if (postpq->y2r && postpq->y2r->enable) {
			hw_post_pipe_top->ops.y2r_enable(&hw_post_pipe_top->hw, true);
		} else {
			hw_post_pipe_top->ops.y2r_enable(&hw_post_pipe_top->hw, false);
		}
	}
	DPU_DEBUG("-\n");
}

static void color_postpq_commit_feature(struct composer *comp,
		struct color_postpq *postpq)
{
	struct postpq_hw_cfg hw_cfg;

	DPU_DEBUG("+\n");

	for (int i = 0; i < ARRAY_SIZE(g_postpq_payload_array); i++) {
		dpu_mem_set(&hw_cfg, 0, sizeof(struct postpq_hw_cfg));

		if (!g_postpq_payload_array[i].is_int_value) {
			hw_cfg.len = g_postpq_payload_array[i].len;
			hw_cfg.data = g_postpq_payload_array[i].data;
		}
		hw_cfg.value = g_postpq_payload_array[i].value;

		hw_cfg.lm_width = comp->lm_width;
		hw_cfg.lm_height = comp->lm_height;

		hw_cfg.panel_width = comp->pinfo->xres;
		hw_cfg.panel_height = comp->pinfo->yres;

		if (postpq_feature_commit_func[g_postpq_payload_array[i].feature])
			postpq_feature_commit_func[g_postpq_payload_array[i].feature](
					postpq, &hw_cfg);
	}

	postpq_feature_enable(comp, postpq);

	DPU_DEBUG("-\n");
}

static void color_postpq_module_init(struct color_postpq *postpq,
		struct postpq_hw_init_cfg *cfg)
{
	int i = 0;

	for (i = 0; i < POSTPQ_MODULE_MAX; i++) {
		if (postpq_module_init_func[i])
			postpq_module_init_func[i](postpq, cfg);
	}
}

static void color_postpq_flush(struct color_postpq *postpq)
{
	int i = 0;

	for (i = 0; i < POSTPQ_MODULE_MAX; i++) {
		if (postpq_module_flush_func[i])
			postpq_module_flush_func[i](postpq);
	}
}

int color_postpq_pipe_init(struct composer *comp)
{
	struct color_postpq *postpq = NULL;
	struct postpq_hw_init_cfg cfg;

	dpu_check_and_return(!comp || !comp->pinfo, -1,
			"comp or comp->pinfo is null\n");
	postpq = &comp->postpq;

	cfg.hdisplay = comp->lm_width;
	cfg.vdisplay = comp->lm_height;

	color_postpq_module_init(postpq, &cfg);
	color_postpq_flush(postpq);

	DPU_DEBUG("postpq pipe init, input display wxh = %d x %d\n",
			cfg.hdisplay, cfg.vdisplay);
	return 0;
}

static void color_postpq_update_cfg(struct color_postpq *postpq)
{
	DPU_DEBUG("+\n");
	g_postpq_payload_array[DPU_CRTC_POSTPQ_DITHER_LITE_EN].value = postpq->dither_lite_en;

	UPDATE_CFG(postpq, gce, gce, DPU_CRTC_POSTPQ_GCE, DPU_CRTC_POSTPQ_GCE_EN);
	UPDATE_CFG(postpq, lm, lm, DPU_CRTC_POSTPQ_LM, DPU_CRTC_POSTPQ_LM_EN);
	UPDATE_CFG(postpq, mulmatrix, matrix, DPU_CRTC_POSTPQ_MUL_MATRIX, DPU_CRTC_POSTPQ_MUL_MATRIX_EN);
	UPDATE_CFG(postpq, cm, cm, DPU_CRTC_POSTPQ_CM, DPU_CRTC_POSTPQ_CM_EN);
	UPDATE_CFG(postpq, de, de,DPU_CRTC_POSTPQ_DE, DPU_CRTC_POSTPQ_DE_EN);
	UPDATE_CFG(postpq, spr, spr, DPU_CRTC_POSTPQ_SPR, DPU_CRTC_POSTPQ_SPR_EN);
	UPDATE_CFG(postpq, r2y, matrix, DPU_CRTC_POSTPQ_R2Y, DPU_CRTC_POSTPQ_R2Y_EN);
	UPDATE_CFG(postpq, scaler, scaler, DPU_CRTC_POSTPQ_SCALER, DPU_CRTC_POSTPQ_SCALER_EN);
	UPDATE_CFG(postpq, y2r, matrix, DPU_CRTC_POSTPQ_Y2R, DPU_CRTC_POSTPQ_Y2R_EN);
	UPDATE_CFG(postpq, lut3d, lut3d, DPU_CRTC_POSTPQ_3DLUT, DPU_CRTC_POSTPQ_3DLUT_EN);
	UPDATE_CFG(postpq, cscmatrix, matrix, DPU_CRTC_POSTPQ_CSC_MATRIX, DPU_CRTC_POSTPQ_CSC_MATRIX_EN);
	UPDATE_CFG(postpq, gma, gamma, DPU_CRTC_POSTPQ_USR_GAMMA, DPU_CRTC_POSTPQ_USR_GAMMA_EN);
	UPDATE_CFG(postpq, dither, dither, DPU_CRTC_POSTPQ_DITHER, DPU_CRTC_POSTPQ_DITHER_EN);
	UPDATE_CFG(postpq, hist, hist, DPU_CRTC_POSTPQ_HIST, DPU_CRTC_POSTPQ_HIST_READ_MODE);
	UPDATE_CFG(postpq, rc, rc, DPU_CRTC_POSTPQ_RC, DPU_CRTC_POSTPQ_RC_REGION);
	UPDATE_CFG(postpq, color_matrix, matrix, DPU_CRTC_POSTPQ_COLOR_MATRIX, DPU_CRTC_POSTPQ_COLOR_MATRIX_EN);

	DPU_DEBUG("-\n");
}

static int color_postpq_commit(struct composer *comp)
{
	struct color_postpq *postpq = NULL;

	DPU_DEBUG("+\n");
	dpu_check_and_return(!comp || !comp->pinfo, -1, "comp or comp->pinfo is null\n");
	postpq = &comp->postpq;

	/* update postpq config in uefi */
	color_postpq_update_cfg(postpq);

	color_postpq_commit_feature(comp, postpq);

	color_postpq_flush(postpq);

	DPU_DEBUG("-\n");
	return 0;
}

struct color_postpq_funcs postpq_funcs = {
	.commit = color_postpq_commit,
	.pipe_init = color_postpq_pipe_init,
};

/* init postpq object, and platform private init/commit/flush callbacks */
void dpu_mixer_color_postpq_init(struct color_postpq *postpq,
		display_post_t *in_post)
{
	DPU_DEBUG("+\n");

	dpu_check_and_no_retval(!postpq, "postpq is null\n");

	postpq->funcs = &postpq_funcs;
	postpq->enable = true;
	postpq->dither_lite_en = in_post->dither_lite_en;

	postpq->ltm = &in_post->ltm_param;
	postpq->mulmatrix = &in_post->mulmatrix_param;
	postpq->r2y = &in_post->r2y_param;
	postpq->scaler = &in_post->scaler_v1_param;
	postpq->y2r = &in_post->y2r_param;
	postpq->lut3d = &in_post->lut3d_v1_param;
	postpq->cscmatrix = &in_post->cscmatrix_param;
	postpq->gma = &in_post->gma_param;
	postpq->dither = &in_post->dither_param;
	postpq->hist = &in_post->hist_param;
	postpq->rc = in_post->rc_param;

	postpq->gce = &in_post->gce;
	postpq->lm = &in_post->lm;
	postpq->cm = &in_post->cm;
	postpq->de = &in_post->de;
	postpq->spr = &in_post->spr;
	postpq->color_matrix = &in_post->color_matrix;

	/* postpq callback funcs init */
	postpq_feature_commit_funcs_init(postpq_feature_commit_func);
	postpq_module_flush_funcs_init(postpq_module_flush_func);
	postpq_module_init_funcs_init(postpq_module_init_func);

	DPU_DEBUG("-\n");
}

int32_t postpq_hw_blk_resource_get(struct color_postpq *postpq, int16_t id)
{
	struct dpu_hw_blk *hw_blk;

	DPU_DEBUG("+\n");

	hw_blk = get_hw_blk(BLK_POST_PIPE_TOP, id);
	dpu_check_and_return(!hw_blk, -1, "get hw blk failed\n");
	postpq->hw_post_pipe_top = to_dpu_hw_post_pipe_top(hw_blk);
	postpq->hw_pq_top = NULL;

	if (!postpq->enable) {
		DPU_DEBUG("postpq not enable\n");
		return 0;
	}

	hw_blk = get_hw_blk(BLK_POST_GCE, id);
	dpu_check_and_return(!hw_blk, -1, "get hw blk failed\n");
	postpq->hw_gce = to_dpu_hw_post_gce(hw_blk);

	if (id == 0) {
		hw_blk = get_hw_blk(BLK_POST_SCALER, 0);
		dpu_check_and_return(!hw_blk, -1, "get hw blk failed\n");
		postpq->hw_scaler = to_dpu_hw_post_scaler(hw_blk);

		hw_blk = get_hw_blk(BLK_POST_LM, id);
		dpu_check_and_return(!hw_blk, -1, "get hw blk failed\n");
		postpq->hw_lm = to_dpu_hw_post_lm(hw_blk);

		hw_blk = get_hw_blk(BLK_POST_DE, id);
		dpu_check_and_return(!hw_blk, -1, "get hw blk failed\n");
		postpq->hw_de = to_dpu_hw_post_de(hw_blk);

		hw_blk = get_hw_blk(BLK_POST_SPR, id);
		dpu_check_and_return(!hw_blk, -1, "get hw blk failed\n");
		postpq->hw_spr = to_dpu_hw_post_spr(hw_blk);

		hw_blk = get_hw_blk(BLK_POST_HIST, id);
		dpu_check_and_return(!hw_blk, -1, "get hw blk failed\n");
		postpq->hw_hist = to_dpu_hw_post_hist(hw_blk);
	}

	if (id == 0 || id == 1) {
		hw_blk = get_hw_blk(BLK_POST_CM, id);
		dpu_check_and_return(!hw_blk, -1, "get hw blk failed\n");
		postpq->hw_cm = to_dpu_hw_post_cm(hw_blk);

		hw_blk = get_hw_blk(BLK_POST_3DLUT, id);
		dpu_check_and_return(!hw_blk, -1, "get hw blk failed\n");
		postpq->hw_3dlut = to_dpu_hw_post_3dlut(hw_blk);

		hw_blk = get_hw_blk(BLK_POST_COLOR_MATRIX, id);
		dpu_check_and_return(!hw_blk, -1, "get hw blk failed\n");
		postpq->hw_color_matrix = to_dpu_hw_post_color_matrix(hw_blk);
	}

	hw_blk = get_hw_blk(BLK_POST_GAMMA, id);
	dpu_check_and_return(!hw_blk, -1, "get hw blk failed\n");
	postpq->hw_gamma = to_dpu_hw_post_gamma(hw_blk);

	DPU_DEBUG("-\n");
	return 0;
}

void *to_dpu_hw_post_feature(uint32_t feature, struct color_postpq *postpq)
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
	case HW_POST_SPR:
		return postpq->hw_spr;
	default:
		break;
	}

	return NULL;
}
