// SPDX-License-Identifier: GPL-2.0-only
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

#include "dpu_composer_x.h"
#include "dpu_hw_mixer_ops.h"


#define CMDLIST_RESET_RESERVE_CFG        0x3c

/* mixer max supported layer num */
#define MIXER_MAX_LAYER_NUM            16

/* calculate the increase offset between each layer register */
#define INCREASE_OFFSET (DPU_COMPOSER_X_LYR1_X_START_END - DPU_COMPOSER_X_LYR0_X_START_END)

/* the shift and length of each layer are equal */
#define LAYER_AREA_LEFT_OFFSET(layer_zorder)                                       \
		(DPU_COMPOSER_X_LYR0_X_START_END + (layer_zorder * INCREASE_OFFSET))

/* the shift and length of each layer are equal */
#define LAYER_AREA_TOP_OFFSET(layer_zorder)                                        \
		(DPU_COMPOSER_X_LYR0_Y_START_END + (layer_zorder * INCREASE_OFFSET))

/* the shift and length of each layer are equal */
#define LAYER_SOLID_COLOR_R_OFFSET(layer_zorder)                                   \
		(LAYER00_SOLID_COLOR_R_OFFSET + (layer_zorder * INCREASE_OFFSET))
#define LAYER_SOLID_COLOR_R_SHIFT      LAYER00_SOLID_COLOR_R_SHIFT
#define LAYER_SOLID_COLOR_R_LENGTH     LAYER00_SOLID_COLOR_R_LENGTH

/* the shift and length of each layer are equal */
#define LAYER_SOLID_COLOR_G_OFFSET(layer_zorder)                                   \
		(LAYER00_SOLID_COLOR_G_OFFSET + (layer_zorder * INCREASE_OFFSET))
#define LAYER_SOLID_COLOR_G_SHIFT      LAYER00_SOLID_COLOR_G_SHIFT
#define LAYER_SOLID_COLOR_G_LENGTH     LAYER00_SOLID_COLOR_G_LENGTH

/* the shift and length of each layer are equal */
#define LAYER_SOLID_COLOR_B_OFFSET(layer_zorder)                                   \
		(LAYER00_SOLID_COLOR_B_OFFSET + (layer_zorder * INCREASE_OFFSET))
#define LAYER_SOLID_COLOR_B_SHIFT      LAYER00_SOLID_COLOR_B_SHIFT
#define LAYER_SOLID_COLOR_B_LENGTH     LAYER00_SOLID_COLOR_B_LENGTH

/* the shift and length of each layer are equal */
#define LAYER_SOLID_COLOR_A_OFFSET(layer_zorder)                                   \
		(DPU_COMPOSER_X_LYR0_SOLID_R + (layer_zorder * INCREASE_OFFSET))
#define LAYER_SOLID_COLOR_A_SHIFT      LAYER00_SOLID_COLOR_A_SHIFT
#define LAYER_SOLID_COLOR_A_LENGTH     LAYER00_SOLID_COLOR_A_LENGTH
#define LAYER_BLEND_MODE_SHIFT         LAYER00_BLEND_MODE_SHIFT
#define LAYER_BLEND_MODE_LENGTH        LAYER00_BLEND_MODE_LENGTH
#define LAYER_SOLID_AREA_MODE_SHIFT    LAYER00_SOLID_AREA_MODE_SHIFT
#define LAYER_SOLID_AREA_MODE_LENGTH   LAYER00_SOLID_AREA_MODE_LENGTH
#define LAYER_SPE_ALPHA_MODE_SHIFT     LAYER00_SPE_ALPHA_MODE_SHIFT
#define LAYER_SPE_ALPHA_MODE_LENGTH    LAYER00_SPE_ALPHA_MODE_LENGTH
#define LAYER_COLORKEY_EN_SHIFT        LAYER00_COLORKEY_EN_SHIFT
#define LAYER_COLORKEY_EN_LENGTH       LAYER00_COLORKEY_EN_LENGTH

/* the shift and length of each layer are equal */
#define COMP_LYR_START_END_OFFSET(layer_zorder)                                              \
		(DPU_COMPOSER_X_LYR0_X_START_END + (layer_zorder * 0x1c))
#define COMP_LYR_Y_START_END_OFFSET(layer_zorder)                                              \
		(DPU_COMPOSER_X_LYR0_Y_START_END + (layer_zorder * 0x1c))

#define COMP_LYR_BLEND_OFFSET(layer_zorder)                                        \
		(DPU_COMPOSER_X_LYR0_BLEND + (layer_zorder * 0x1c))

#define COMP_LYR_SOLID_R_OFFSET(layer_zorder)                                        \
		(DPU_COMPOSER_X_LYR0_SOLID_R + (layer_zorder * 0x1c))

#define COMP_LYR_SOLID_G_OFFSET(layer_zorder)                                        \
		(DPU_COMPOSER_X_LYR0_SOLID_G + (layer_zorder * 0x1c))

#define COMP_LYR_SOLID_BA_OFFSET(layer_zorder)                                        \
		(DPU_COMPOSER_X_LYR0_SOLID_B_A + (layer_zorder * 0x1c))

#define COMP_LYR_CTRL_OFFSET(layer_zorder)                                        \
		(DPU_COMPOSER_X_LYR0_CTRL + (layer_zorder * 0x1c))


#define LAYER_EN_SHIFT                 LAYER00_EN_SHIFT
#define LAYER_EN_LENGTH                LAYER00_EN_LENGTH
#define LAYER_BLEND_SEL_SHIFT          LAYER00_BLEND_SEL_SHIFT
#define LAYER_BLEND_SEL_LENGTH         LAYER00_BLEND_SEL_LENGTH
#define LAYER_SOLID_EN_SHIFT           LAYER00_SOLID_EN_SHIFT
#define LAYER_SOLID_EN_LENGTH          LAYER00_SOLID_EN_LENGTH
#define LAYER_DMA_ID_SHIFT             LAYER00_DMA_ID_SHIFT
#define LAYER_DMA_ID_LENGTH            LAYER00_DMA_ID_LENGTH
#define LAYER_LAYER_ALPHA_SHIFT        LAYER00_LAYER_ALPHA_SHIFT
#define LAYER_LAYER_ALPHA_LENGTH       LAYER00_LAYER_ALPHA_LENGTH
#define LAYER_ALPHA_RATIO_SHIFT        LAYER00_ALPHA_RATIO_SHIFT
#define LAYER_ALPHA_RATIO_LENGTH       LAYER00_ALPHA_RATIO_LENGTH

#define GET_LOW_16BITS(value_u32)      (value_u32 & 0xffff)
#define GET_HIGH_16BITS(value_u32)     ((value_u32 >> 16) & 0xffff)

#define ROI_X_BASE(roi_id)             (ROI_X_BASE_0 + roi_id * 0x4)
#define ROI_Y_BASE(roi_id)             (ROI_Y_BASE_0 + roi_id * 0x4)
#define ROI_W_BASE(roi_id)             (ROI_W_BASE_0 + roi_id * 0x4)
#define ROI_H_BASE(roi_id)             (ROI_H_BASE_0 + roi_id * 0x4)
#define RIO_CRC_RES(roi_id)            (CRC_RES_BASE_0 + roi_id * 0x4)
#define RIO_CRC_XOR_OUT(roi_id)        (XOR_OUT_BASE_0 + roi_id * 0x4)

/**
 * mixer_alpha_ratio_mode - set alpha ratio validity
 * @ALPHA_RATIO_ENABLE: enable use alpha_ratio under normal blend mode
 * @ALPHA_RATIO_DISABLE: disable use alpha_ratio under normal blend mode
 */
enum mixer_alpha_ratio_mode {
	ALPHA_RATIO_ENABLE = 0,
	ALPHA_RATIO_DISABLE = 1,
};

/**
 * mixer_alpha_mode - mixer alpha mode object
 * @ALPHA_MODE_LAYER: using layer alpha
 * @ALPHA_MODE_PIXEL: using pixel alpha
 * @ALPHA_MODE_BOTH: using layer & pixel alpha
 */
enum mixer_alpha_mode {
	ALPHA_MODE_LAYER = 0,
	ALPHA_MODE_PIXEL = 1,
	ALPHA_MODE_BOTH = 2,
};

/**
 * mixer_blend_mode - mixer blend mode object
 * @BLEND_MODE_NORMAL: normal blend mode
 * @BLEND_MODE_PREMULTI: pre_multiply blend mode
 * @BLEND_MODE_SPECIAL: special blend mode
 */
enum mixer_blend_mode {
	BLEND_MODE_NORMAL = 0,
	BLEND_MODE_PREMULTI = 1,
	BLEND_MODE_SPECIAL = 2,
};

/**
 * mixer_layer_alpha_use_mode - layer alpha use mode
 * @ALPHA_FROM_USER: set layer alpha by user: struct mixer_blend_cfg-layer_alpha
 * @ALPHA_MAX: set the layer alpha value to the 0xff
 * @ALPHA_ZERO: set the layer alpha value to 0
 * @ALPHA_NO_USER: don't set layer alpha
 */
enum mixer_layer_alpha_use_mode {
    ALPHA_FROM_USER = 0,
    ALPHA_MAX = 1,
    ALPHA_ZERO = 2,
    ALPHA_NO_USER = 3,
};

/**
 * mixer_hw_blend_cfg - mixer hardware blend mode configuration object
 * @blend_mode: composer blend mode
 * @alpha_mode: composer alpha mode
 * @layer_alpha: layer alpha value,
 */
struct mixer_hw_blend_cfg {
	uint8_t blend_mode;
	uint8_t alpha_mode;
	int8_t layer_alpha;
};

struct comp_lyr_blend_cfg {
	uint8_t blend_sel;
	uint8_t blend_mode;
	bool spe_alpha_mode;
	int8_t layer_alpha;
	int8_t layer_alpha_ratio;
};


/**
 * mixer_hw_blend_cfg_id - select a configuration in g_hw_blend_cfg
 */
enum mixer_hw_blend_cfg_id {
	DPU_BLEND_SRC = 0,   /*  r = s                      */
	DPU_BLEND_DST,       /*  r = d                      */
	DPU_BLEND_SRC_OVER,  /*  r = s + d*(1-sa)           */
	DPU_BLEND_CFG0,      /*  r = s*la + d*(1-la)        */
	DPU_BLEND_CFG1,      /*  r = s*sa + d*(1-sa)        */
	DPU_BLEND_CFG2,      /*  r = s*sa + d*(1-sa)        */
	DPU_BLEND_CFG3,      /*  r = d                      */
	DPU_BLEND_CFG4,      /*  r = s*sa*la + d*(1-sa*la)  */
	DPU_BLEND_CFG5,      /*  r = s                      */
	DPU_BLEND_CFG6,      /*  r = s + d                  */
	DPU_BLEND_CFG7,      /*  r = s + d*(1-la)           */
	DPU_BLEND_CFG8,      /*  r = s + d*(1-sa)           */
	DPU_BLEND_CFG9,      /*  r = s + d                  */
	DPU_BLEND_CFG10,     /*  r = s*la + d*(1 - sa*la)   */
	DPU_BLEND_CFG11,     /*  r = s + d                  */
	DPU_BLEND_CFG12,     /*  r = s                      */
	DPU_BLEND_CFG13,     /*  r = s + d*la               */
	DPU_BLEND_CFG14,     /*  r = s + d*sa               */
	DPU_BLEND_CFG15,     /*  r = s + d*sa               */
	DPU_BLEND_CFG16,     /*  r = s                      */
	DPU_BLEND_CFG17,     /*  r = s + d*sa*la            */
	DPU_BLEND_CFG_MAX,
};

static struct mixer_hw_blend_cfg g_hw_blend_cfg[DPU_BLEND_CFG_MAX] = {
	{BLEND_MODE_NORMAL, ALPHA_MODE_LAYER, ALPHA_MAX},         /* DPU_BLEND_SRC */
	{BLEND_MODE_NORMAL, ALPHA_MODE_LAYER, ALPHA_ZERO},        /* DPU_BLEND_DST */
	{BLEND_MODE_PREMULTI, ALPHA_MODE_BOTH, ALPHA_MAX},        /* DPU_BLEND_SRC_OVER */
	{BLEND_MODE_NORMAL, ALPHA_MODE_LAYER, ALPHA_FROM_USER},   /* DPU_BLEND_CFG0 */
	{BLEND_MODE_NORMAL, ALPHA_MODE_PIXEL, ALPHA_NO_USER},     /* DPU_BLEND_CFG1 */
	{BLEND_MODE_NORMAL, ALPHA_MODE_BOTH, ALPHA_MAX},          /* DPU_BLEND_CFG2 */
	{BLEND_MODE_NORMAL, ALPHA_MODE_BOTH, ALPHA_ZERO},         /* DPU_BLEND_CFG3 */
	{BLEND_MODE_NORMAL, ALPHA_MODE_BOTH, ALPHA_FROM_USER},    /* DPU_BLEND_CFG4 */
	{BLEND_MODE_PREMULTI, ALPHA_MODE_LAYER, ALPHA_MAX},       /* DPU_BLEND_CFG5 */
	{BLEND_MODE_PREMULTI, ALPHA_MODE_LAYER, ALPHA_ZERO},      /* DPU_BLEND_CFG6 */
	{BLEND_MODE_PREMULTI, ALPHA_MODE_LAYER, ALPHA_FROM_USER}, /* DPU_BLEND_CFG7 */
	{BLEND_MODE_PREMULTI, ALPHA_MODE_PIXEL, ALPHA_NO_USER},   /* DPU_BLEND_CFG8 */
	{BLEND_MODE_PREMULTI, ALPHA_MODE_BOTH, ALPHA_ZERO},       /* DPU_BLEND_CFG9 */
	{BLEND_MODE_PREMULTI, ALPHA_MODE_BOTH, ALPHA_FROM_USER},  /* DPU_BLEND_CFG10 */
	{BLEND_MODE_SPECIAL, ALPHA_MODE_LAYER, ALPHA_MAX},        /* DPU_BLEND_CFG11 */
	{BLEND_MODE_SPECIAL, ALPHA_MODE_LAYER, ALPHA_ZERO},       /* DPU_BLEND_CFG12 */
	{BLEND_MODE_SPECIAL, ALPHA_MODE_LAYER, ALPHA_FROM_USER},  /* DPU_BLEND_CFG13 */
	{BLEND_MODE_SPECIAL, ALPHA_MODE_PIXEL, ALPHA_NO_USER},    /* DPU_BLEND_CFG14 */
	{BLEND_MODE_SPECIAL, ALPHA_MODE_BOTH, ALPHA_MAX},         /* DPU_BLEND_CFG15 */
	{BLEND_MODE_SPECIAL, ALPHA_MODE_BOTH, ALPHA_ZERO},        /* DPU_BLEND_CFG16 */
	{BLEND_MODE_SPECIAL, ALPHA_MODE_BOTH, ALPHA_FROM_USER},   /* DPU_BLEND_CFG17 */
};

const char *to_blend_mode_str(enum dpu_blend_mode blend_mode)
{
	const char *dpu_blend_mode_name_list[3] = {
		"Premulti",
		"Coverage",
		"None",
	};

	return dpu_blend_mode_name_list[blend_mode];
}

static void dpu_hw_mixer_layer_area_setup(struct dpu_hw_blk *hw,
		uint8_t layer_zorder, struct dpu_rect_v2 *dst_pos_rect)
{
	dpu_composer_x_lyr15_x_start_end_t lyr_x_pos = {0};
	dpu_composer_x_lyr15_y_start_end_t lyr_y_pos = {0};

	lyr_x_pos.reg.layer15_area_left = dst_pos_rect->x;
	lyr_x_pos.reg.layer15_area_right = dst_pos_rect->x + dst_pos_rect->w - 1;
	DPU_REG_WRITE(hw, LAYER_AREA_LEFT_OFFSET(layer_zorder), lyr_x_pos.val, CMDLIST_WRITE);

	lyr_y_pos.reg.layer15_area_bottom = dst_pos_rect->y + dst_pos_rect->h - 1;
	lyr_y_pos.reg.layer15_area_top = dst_pos_rect->y;
	DPU_REG_WRITE(hw, LAYER_AREA_TOP_OFFSET(layer_zorder), lyr_y_pos.val, CMDLIST_WRITE);
}

static void dpu_hw_mixer_blend_to_hw_cfg(struct mixer_blend_cfg *blend_cfg,
		struct comp_lyr_blend_cfg *out_cfg)
{
	bool has_pixel_alpha;
	bool layer_alpha_valid;
	uint8_t hw_blend_cfg_id;

	has_pixel_alpha = blend_cfg->has_pixel_alpha;
	layer_alpha_valid = (blend_cfg->layer_alpha < 0xff) ? true : false;
	DPU_DEBUG("blend_mode: %d, has_pixel_alpha: %d, layer_alpha_valid: %d\n",blend_cfg->blend_mode, has_pixel_alpha, layer_alpha_valid);
	switch (blend_cfg->blend_mode) {
	case DPU_BLEND_MODE_PREMULTI:
		if (has_pixel_alpha)
			hw_blend_cfg_id = (layer_alpha_valid) ? DPU_BLEND_CFG10 :
					DPU_BLEND_SRC_OVER;
		else
			hw_blend_cfg_id = (layer_alpha_valid) ? DPU_BLEND_CFG10 :
					DPU_BLEND_SRC;
		break;
	case DPU_BLEND_MODE_COVERAGE:
		if (has_pixel_alpha)
			hw_blend_cfg_id = (layer_alpha_valid) ? DPU_BLEND_CFG4 :
					DPU_BLEND_CFG1;
		else
			hw_blend_cfg_id = (layer_alpha_valid) ? DPU_BLEND_CFG0 :
					DPU_BLEND_SRC;
		break;
	case DPU_BLEND_MODE_NONE:
		if (has_pixel_alpha)
			hw_blend_cfg_id = DPU_BLEND_SRC;
		else
			hw_blend_cfg_id = DPU_BLEND_CFG0;
		break;
	default:
		hw_blend_cfg_id = DPU_BLEND_SRC;
		break;
	}

	if (hw_blend_cfg_id >= DPU_BLEND_CFG_MAX) {
		DPU_ERROR("invalid hw_blend_cfg_id: %d\n", hw_blend_cfg_id);
		return;
	}

	out_cfg->blend_sel = g_hw_blend_cfg[hw_blend_cfg_id].alpha_mode;
	out_cfg->blend_mode = g_hw_blend_cfg[hw_blend_cfg_id].blend_mode;
	out_cfg->spe_alpha_mode = ALPHA_RATIO_DISABLE;

	switch (g_hw_blend_cfg[hw_blend_cfg_id].layer_alpha) {
	case ALPHA_FROM_USER:
		out_cfg->layer_alpha = blend_cfg->layer_alpha;
		break;
	case ALPHA_ZERO:
		out_cfg->layer_alpha = 0x0;
		break;
	case ALPHA_MAX:
	default:
		out_cfg->layer_alpha = 0xff;
		break;
	}
}

static void dpu_hw_mixer_img_roi_crc_init(struct dpu_hw_blk *hw)
{
	uint32_t crc_init_addr;

	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	for (int i = 0; i < ROI_MAX; ++i) {
		crc_init_addr = CRC_INIT_BASE_0 + i * 0x4;
		DPU_REG_WRITE(hw, crc_init_addr, 0xffff, CMDLIST_WRITE);
	}
}

uint64_t dpu_hw_mixer_img_crc_get(struct dpu_hw_blk *hw, int id)
{
	uint64_t crc_res;

	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return -1;
	}

	crc_res = DPU_REG_READ(hw, RIO_CRC_RES(id));
	return crc_res;
}

static void dpu_hw_mixer_img_crc_enable(struct dpu_hw_blk *hw,
	struct mixer_dma_layer_cfg *cmps_dma_cfg)
{
	uint32_t ans = 0;

	ans = 0xffff;
	DPU_REG_WRITE(hw, DPU_COMPOSER_X_CRC_EN, ans, CMDLIST_WRITE);
}

static void dpu_hw_mixer_img_crc_config(struct dpu_hw_blk *hw,
		struct mixer_dma_layer_cfg *cmps_dma_cfg)
{
	dpu_composer_x_roi_x_0_t roi_x = {0};
	dpu_composer_x_roi_y_0_t roi_y = {0};
	dpu_composer_x_roi_h_0_t roi_h = {0};
	dpu_composer_x_roi_w_0_t roi_w = {0};

	if (!hw || !cmps_dma_cfg || !cmps_dma_cfg->crc_en) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	for (int i = 0; i < ROI_MAX; ++i) {
		roi_x.reg.roi_x_0 = cmps_dma_cfg->roi_info[i].roi_x;
		roi_y.reg.roi_y_0 = cmps_dma_cfg->roi_info[i].roi_y;
		roi_h.reg.roi_h_0 = cmps_dma_cfg->roi_info[i].roi_h;
		roi_w.reg.roi_w_0 = cmps_dma_cfg->roi_info[i].roi_w;

		DPU_REG_WRITE(hw, ROI_X_BASE(cmps_dma_cfg->roi_info[i].id), roi_x.val, CMDLIST_WRITE);
		DPU_REG_WRITE(hw, ROI_Y_BASE(cmps_dma_cfg->roi_info[i].id), roi_y.val, CMDLIST_WRITE);
		DPU_REG_WRITE(hw, ROI_W_BASE(cmps_dma_cfg->roi_info[i].id), roi_w.val, CMDLIST_WRITE);
		DPU_REG_WRITE(hw, ROI_H_BASE(cmps_dma_cfg->roi_info[i].id), roi_h.val, CMDLIST_WRITE);
	}

	dpu_hw_mixer_img_crc_enable(hw, cmps_dma_cfg);
}

void dpu_hw_mixer_module_enable(struct dpu_hw_blk *hw, bool enable)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_COMPOSER_X_CMPS_EN, enable, CMDLIST_WRITE);
}

void dpu_hw_mixer_dst_w_h_config(struct dpu_hw_blk *hw,
		uint16_t dst_w, uint16_t dst_h, bool cfg_method)
{
	dpu_composer_x_cmps_size_t comp_size = {0};

	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}
	comp_size.reg.dst_w = dst_w;
	comp_size.reg.dst_h = dst_h;

	//stub
	DPU_REG_WRITE(hw, DPU_COMPOSER_X_CMPS_EN, 1, cfg_method);

	DPU_REG_WRITE(hw, DPU_COMPOSER_X_CMPS_SIZE, comp_size.val, cfg_method);
}

void dpu_hw_mixer_bg_color_config(struct dpu_hw_blk *hw,
		struct mixer_color_cfg *bg_color, bool cfg_method)
{
	if (!hw || !bg_color) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_COMPOSER_X_BG_COLOR_R, bg_color->r, cfg_method);
	DPU_REG_WRITE(hw, DPU_COMPOSER_X_BG_COLOR_G, bg_color->g, cfg_method);
	DPU_REG_WRITE(hw, DPU_COMPOSER_X_BG_COLOR_B, bg_color->b, cfg_method);
	DPU_REG_WRITE(hw, DPU_COMPOSER_X_BG_COLOR_A, bg_color->a, cfg_method);
}

void dpu_hw_mixer_dma_layer_config(struct dpu_hw_blk *hw,
		struct mixer_dma_layer_cfg *cmps_dma_cfg)
{
	dpu_composer_x_lyr15_ctrl_t lyr_ctrl = {0};
	dpu_composer_x_lyr15_blend_t lyr_blend = {0};
	struct comp_lyr_blend_cfg lyr_blend_cfg = {0};
	uint8_t id;

	if (!hw || !cmps_dma_cfg) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	id = cmps_dma_cfg->layer_zorder;
	if (!cmps_dma_cfg->layer_en) {
		/* Disable the use of layer */
		DPU_REG_WRITE(hw, COMP_LYR_CTRL_OFFSET(id), false, CMDLIST_WRITE);
		return;
	}

	/* set layer area: left/right/top/bottom */
	dpu_hw_mixer_layer_area_setup(hw, id, &cmps_dma_cfg->dst_pos_rect);

	/* upload hw layer blend:blend_mode/alpha_mode/layer_alpha */
	dpu_hw_mixer_blend_to_hw_cfg(&cmps_dma_cfg->blend_cfg, &lyr_blend_cfg);

	lyr_blend.reg.layer15_blend_sel = lyr_blend_cfg.blend_sel;
	lyr_blend.reg.layer15_blend_mode = lyr_blend_cfg.blend_mode;
	lyr_blend.reg.layer15_spe_alpha_mode = lyr_blend_cfg.spe_alpha_mode;
	lyr_blend.reg.layer15_alpha_ratio = lyr_blend_cfg.layer_alpha_ratio;
	lyr_blend.reg.layer15_layer_alpha = lyr_blend_cfg.layer_alpha;

	/* when only use pixel alpha, don't merge layer alpha value */
	 if (lyr_blend_cfg.blend_sel != ALPHA_MODE_PIXEL)
		lyr_blend.reg.layer15_layer_alpha = lyr_blend_cfg.layer_alpha;

	/* when crc test enabled , layer should in pixel mode & normal mode */
	if (cmps_dma_cfg->crc_en) {
		lyr_blend.reg.layer15_blend_sel = ALPHA_MODE_PIXEL;
		lyr_blend.reg.layer15_blend_mode = 0; // normal mode
	}

	DPU_REG_WRITE(hw, COMP_LYR_BLEND_OFFSET(id), lyr_blend.val, CMDLIST_WRITE);

	lyr_ctrl.reg.layer15_en = true;
	lyr_ctrl.reg.layer15_dma_id = cmps_dma_cfg->rdma_id;

	DPU_REG_WRITE(hw, COMP_LYR_CTRL_OFFSET(id), lyr_ctrl.val, CMDLIST_WRITE);

	if (cmps_dma_cfg->crc_en && id == 0)
		dpu_hw_mixer_img_crc_config(hw, cmps_dma_cfg);
}

void dpu_hw_mixer_solid_layer_config(struct dpu_hw_blk *hw,
		struct mixer_solid_layer_cfg *solid_cfg)
{
	struct comp_lyr_blend_cfg lyr_blend_cfg = {0};
	dpu_composer_x_lyr15_blend_t lyr_blend = {0};
	dpu_composer_x_lyr15_solid_b_a_t lyr_solid_ba = {0};
	dpu_composer_x_lyr15_solid_r_t lyr_solid_r = {0};
	dpu_composer_x_lyr15_solid_g_t lyr_solid_g = {0};
	dpu_composer_x_lyr15_ctrl_t lyr_solid_ctrl = {0};
	uint8_t id;

	if (!hw || !solid_cfg) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	id = solid_cfg->layer_zorder;

	if (!solid_cfg->layer_en) {
		/* disable the use of layer */
		DPU_REG_WRITE(hw, COMP_LYR_CTRL_OFFSET(id), false, CMDLIST_WRITE);
		return;
	}

	/* set layer area: left/right/top/bottom */
	dpu_hw_mixer_layer_area_setup(hw, id, &solid_cfg->dst_pos_rect);

	lyr_solid_r.reg.layer15_solid_color_r = solid_cfg->color.r;
	lyr_solid_g.reg.layer15_solid_color_g = solid_cfg->color.g;
	lyr_solid_ba.reg.layer15_solid_color_b = solid_cfg->color.b;
	lyr_solid_ba.reg.layer15_solid_color_a = solid_cfg->color.a;

	/* set the R/G/B/ for solid */
	DPU_REG_WRITE(hw, COMP_LYR_SOLID_R_OFFSET(id), lyr_solid_r.val, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, COMP_LYR_SOLID_G_OFFSET(id), lyr_solid_g.val, CMDLIST_WRITE);
	DPU_REG_WRITE(hw, COMP_LYR_SOLID_BA_OFFSET(id), lyr_solid_ba.val, CMDLIST_WRITE);

		/* upload hw layer blend:blend_mode/alpha_mode/layer_alpha */
	dpu_hw_mixer_blend_to_hw_cfg(&solid_cfg->blend_cfg, &lyr_blend_cfg);
	lyr_blend.reg.layer15_blend_sel = lyr_blend_cfg.blend_sel;
	lyr_blend.reg.layer15_blend_mode = lyr_blend_cfg.blend_mode; //ok  normal mutilple special
	lyr_blend.reg.layer15_spe_alpha_mode = lyr_blend_cfg.spe_alpha_mode;
	lyr_blend.reg.layer15_alpha_ratio = lyr_blend_cfg.layer_alpha_ratio;
	lyr_blend.reg.layer15_layer_alpha = lyr_blend_cfg.layer_alpha;
	/* when only use pixel alpha, don't merge layer alpha value */
	if (lyr_blend_cfg.blend_sel != ALPHA_MODE_PIXEL)
		lyr_blend.reg.layer15_layer_alpha = lyr_blend_cfg.layer_alpha;

	DPU_REG_WRITE(hw, COMP_LYR_BLEND_OFFSET(id), lyr_blend.val, CMDLIST_WRITE);

	lyr_solid_ctrl.reg.layer15_en = solid_cfg->layer_en;
	lyr_solid_ctrl.reg.layer15_solid_en = true;
	lyr_solid_ctrl.reg.layer15_solid_area_mode = solid_cfg->solid_area_mode;
	//0x70
	DPU_REG_WRITE(hw, COMP_LYR_CTRL_OFFSET(id), lyr_solid_ctrl.val, CMDLIST_WRITE);
}

void dpu_hw_mixer_reset(struct dpu_hw_blk *hw, bool cfg_method)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_COMPOSER_X_REG_DEFAULT_NS, 1, cfg_method);
	DPU_REG_WRITE(hw, CMDLIST_RESET_RESERVE_CFG, 0, cfg_method);

	dpu_hw_mixer_img_roi_crc_init(hw);
}

const char* get_blend_mode_str(uint32_t blend_mode)
{
	switch (blend_mode) {
	case 0:
		return "normal";
	case 1:
		return "mutilple";
	case 2:
		return "special";
	default:
		return "unknown";
	}
}

void dpu_hw_mixer_status_dump(struct dpu_hw_blk *hw)
{
	char s[128] = {0};
	uint32_t value;
	uint32_t left_right_value;
	uint32_t top_bottom_value;
	uint32_t comps_width_height;
	uint32_t comps_proc_location;
	uint32_t cmps_size;
	uint32_t blend_mode;
	uint32_t alpha;
	uint32_t dma_id;
	int i;

	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	comps_proc_location = DPU_REG_READ(hw, DPU_COMPOSER_X_CMPS_PROC_LOC);

	cmps_size = DPU_REG_READ(hw, DPU_COMPOSER_X_CMPS_SIZE);
	DPU_DFX_INFO("mixer", hw->blk_id, s, "cmps width 0x%x, height 0x%x\n",
			GET_LOW_16BITS(cmps_size), GET_HIGH_16BITS(cmps_size));

	for (i = 0; i < MIXER_MAX_LAYER_NUM; i++) {
		uint32_t ctrl_val;
		uint32_t proc_loc;
		uint32_t blend_val;

		ctrl_val = DPU_REG_READ(hw, COMP_LYR_CTRL_OFFSET(i));
		if (!(ctrl_val & 0x1))
			continue;

		proc_loc = DPU_REG_READ(hw, LYR0_15_PROC_LOC_BASE_0 + i * 4);

		/* left[0, 15] and right[16, 31] */
		left_right_value = DPU_REG_READ(hw, LAYER_AREA_LEFT_OFFSET(i));

		/* top[0, 15] and bottom[16, 31] */
		top_bottom_value = DPU_REG_READ(hw, LAYER_AREA_TOP_OFFSET(i));

		dma_id = GET_BITS_VAL(ctrl_val, DPU_COMPOSER_X_LYR0_CTRL_LAYER00_DMA_ID_SHIFT, 4);

		blend_val = DPU_REG_READ(hw, COMP_LYR_BLEND_OFFSET(i));
		blend_mode = GET_BITS_VAL(blend_val, DPU_COMPOSER_X_LYR0_BLEND_LAYER00_BLEND_MODE_SHIFT, 2);
		alpha = GET_BITS_VAL(blend_val, DPU_COMPOSER_X_LYR0_BLEND_LAYER00_LAYER_ALPHA_SHIFT, 8);

		DPU_DFX_INFO("mixer", hw->blk_id, s,
				"layer%d use rdma%d, ltrb(0x%x,0x%x,0x%x,0x%x) proc_location(0x%x) blend(%s) alpha(%d)\n",
				i,
				dma_id,
				GET_LOW_16BITS(left_right_value),
				GET_LOW_16BITS(top_bottom_value),
				GET_HIGH_16BITS(left_right_value),
				GET_HIGH_16BITS(top_bottom_value),
				proc_loc, get_blend_mode_str(blend_mode), alpha);
	}

	value = DPU_REG_READ(hw, DPU_COMPOSER_X_CMPS_PROC_LOC);
	comps_width_height = DPU_REG_READ(hw, DPU_COMPOSER_X_CMPS_SIZE);
	DPU_DFX_INFO("mixer", hw->blk_id, s,
			"comps_wh(0x%x, 0x%x)_proc_location(0x%x)\n",
			GET_LOW_16BITS(comps_width_height),
			GET_HIGH_16BITS(comps_width_height), value);

	if (comps_proc_location != value)
		DPU_DFX_INFO("mixer", hw->blk_id, s, "mixer is working, pro_location(0x%x) -> (0x%x)",
				comps_proc_location, value);
}
