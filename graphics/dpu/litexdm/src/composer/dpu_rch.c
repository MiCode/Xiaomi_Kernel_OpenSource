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

#include "litexdm.h"
#include "dpu_hw_common.h"
#include "dpu_hw_rdma_ops.h"
#include "dpu_format.h"
#include "dpu_hw_cap.h"
#include "dpu_common_info.h"
#include "dpu_res_mgr.h"
#include "dpu_comp_mgr.h"
#include "dpu_log.h"
#include "dpu_pre_color.h"
#include "dpu_hw_dmmu_tbu_ops.h"
#include "dpu_mmu.h"
#include "dpu_flow_ctrl.h"

#define GET_RDMA_AXI_PORT(rch_id) \
		((((rch_id) > RCH_V_1) && ((rch_id) < RCH_G_3)) ? \
		RDMA_AXI_1 : RDMA_AXI_0)
#define LBUF_HALF 2048

static void dpu_plane_get_addr_info(struct rdma_layer_cfg *layer_cfg,
		disp_layer_t *layer_info)
{
	switch (layer_cfg->plane_count) {
	case PLANE_ONE:
		layer_cfg->layer_strides[STRIDE_Y_RGB] = layer_info->strides[STRIDE_Y_RGB];
		layer_cfg->layer_addrs[PLANE_Y] = layer_info->buf_addrs[PLANE_Y];
		break;
	case PLANE_TWO:
		layer_cfg->layer_strides[STRIDE_Y_RGB] = layer_info->strides[STRIDE_Y_RGB];
		layer_cfg->layer_strides[STRIDE_UV] = layer_info->strides[STRIDE_UV];
		layer_cfg->layer_addrs[PLANE_Y] = layer_info->buf_addrs[PLANE_Y];
		layer_cfg->layer_addrs[PLANE_U] = layer_info->buf_addrs[PLANE_U];
		break;
	case PLANE_THREE:
		layer_cfg->layer_strides[STRIDE_Y_RGB] = layer_info->strides[STRIDE_Y_RGB];
		layer_cfg->layer_strides[STRIDE_UV] = layer_info->strides[STRIDE_UV];
		layer_cfg->layer_addrs[PLANE_Y] = layer_info->buf_addrs[PLANE_Y];
		layer_cfg->layer_addrs[PLANE_U] = layer_info->buf_addrs[PLANE_U];
		layer_cfg->layer_addrs[PLANE_V] = layer_info->buf_addrs[PLANE_V];
		break;
	default:
		DPU_ERROR("invalid format plane count: %d\n", layer_cfg->plane_count);
		break;
	}
}

static void dpu_plane_get_exclusive_roi_info(struct rdma_layer_cfg *layer_cfg,
		disp_layer_t *layer_info)
{
	layer_cfg->roi0_en = false;
	layer_cfg->roi1_en = false;

	if ((layer_info->roi0.w > 0) && (layer_info->roi0.h > 0)) {
		layer_cfg->roi0_en = true;
		layer_cfg->roi0_area.x1 = layer_info->roi0.x;
		layer_cfg->roi0_area.x2 = layer_info->roi0.x + layer_info->roi0.w - 1;
		layer_cfg->roi0_area.y1 = layer_info->roi0.y;
		layer_cfg->roi0_area.y2 = layer_info->roi0.y + layer_info->roi0.h - 1;
	}

	if ((layer_info->roi1.w > 0) && (layer_info->roi1.h > 0)) {
		layer_cfg->roi1_en = true;
		layer_cfg->roi1_area.x1 = layer_info->roi1.x;
		layer_cfg->roi1_area.x2 = layer_info->roi1.x + layer_info->roi1.w - 1;
		layer_cfg->roi1_area.y1 = layer_info->roi1.y;
		layer_cfg->roi1_area.y2 = layer_info->roi1.y + layer_info->roi1.h - 1;
	}
}

/* should porting sram software algorithm */
static void dpu_rdma_lbuf_mem_cal(struct rdma_layer_cfg *layer_cfg, uint32_t id)
{
	layer_cfg->lbuf_size = LBUF_HALF;
	layer_cfg->lbuf_base_addr = (id % 2) * LBUF_HALF;
	layer_cfg->lbuf_mem_map = (id % 2) ? false : true;
	layer_cfg->left_lbuf_size = LBUF_HALF;
}

static void dpu_plane_get_layer_cfg(struct rdma_layer_cfg *layer_cfg,
		disp_layer_t *layer_info)
{
	DPU_DEBUG("+\n");

	layer_cfg->pixel_format = layer_info->format;
	layer_cfg->bpp = layer_info->bytes_per_pixel * 8;
	layer_cfg->is_yuv = is_yuv(layer_info->format);
	layer_cfg->is_uv_swap = layer_info->is_uv_swap;
	layer_cfg->is_narrow_yuv = layer_info->is_narrow_yuv;
	layer_cfg->extender_mode = EXTENDER_MODE_NONE;

	layer_cfg->is_afbc = layer_info->is_afbc;
	layer_cfg->is_fbc_split_mode = layer_info->is_fbc_split_mode;
	layer_cfg->is_fbc_32x8 = layer_info->is_fbc_32x8;
	layer_cfg->is_fbc_yuv_transform = layer_info->is_fbc_yuv_transform;
	layer_cfg->is_fbc_tile_mode = layer_info->is_fbc_tile_mode;

	layer_cfg->plane_count = layer_info->plane_count;
	if (layer_cfg->is_afbc)
		layer_cfg->plane_count = PLANE_ONE;

	dpu_plane_get_addr_info(layer_cfg, layer_info);

	layer_cfg->crop_area.x1 = layer_info->src_rect.x;
	layer_cfg->crop_area.x2 = MINUS_ONE(layer_info->src_rect.x + layer_info->src_rect.w);
	layer_cfg->crop_area.y1 = layer_info->src_rect.y;
	layer_cfg->crop_area.y2 = MINUS_ONE(layer_info->src_rect.y + layer_info->src_rect.h);

	layer_cfg->img_size.w = layer_info->width;
	layer_cfg->img_size.h = layer_info->height;

	dpu_plane_get_exclusive_roi_info(layer_cfg, layer_info);

	layer_cfg->layer_flip_mode = layer_info->flip;
	layer_cfg->layer_rot_mode = layer_info->rotation;

	layer_cfg->layer_mixer_y_offset = 0;

	DPU_DEBUG("-\n");
}

int32_t dpu_rch_cfg(struct composer *comp, struct dpu_frame *frame)
{
	struct rdma_layer_cfg layer_cfg = {0};
	struct rdma_pipe_cfg pipe_cfg = {0};
	struct dpu_hw_blk *hw_blk;
	struct dpu_hw_rch *hw_rch;
	disp_layer_t *layer_info;
	uint32_t i;
	int32_t ret;

	dpu_check_and_return(!comp || !frame, -1, "comp or frame is null\n");
	for (i = 0; i < frame->layer_nums; i++) {
		layer_info = &frame->layer_infos[i];
		hw_blk = get_hw_blk(BLK_RCH, layer_info->chn_idx);
		dpu_check_and_return(!hw_blk, -1, "get rch blk failed\n");
		hw_rch = to_dpu_hw_rch(hw_blk);

		comp->rch_hw_blk[layer_info->chn_idx] = hw_rch;
		pipe_cfg.mixer_id = comp->id;
		pipe_cfg.axi_port = GET_RDMA_AXI_PORT(layer_info->chn_idx);
		if (is_offline_scene(frame->scene_id)) {
			pipe_cfg.is_offline = true;
			pipe_cfg.offline_wb_id =
				get_conn_id_from_scene_id(frame->scene_id) -  CONNECTOR_WB0;
		} else {
			pipe_cfg.is_offline = false;
			pipe_cfg.offline_wb_id = 0;
		}

		dpu_plane_get_layer_cfg(&layer_cfg, layer_info);
		dpu_rdma_lbuf_mem_cal(&layer_cfg, layer_info->chn_idx);

		dpu_flow_rdma_qos_get(&layer_cfg.qos_cfg, frame->scene_id);

		dpu_mmu_tbu_bypass(&hw_rch->hw);

		hw_rch->ops.reset(&hw_rch->hw);
		hw_rch->ops.layer_config(&hw_rch->hw, &hw_rch->channel_param, &layer_cfg);
		hw_rch->ops.channel_config(&hw_rch->hw, &hw_rch->channel_param,
				&layer_cfg, &pipe_cfg);
		if (hw_rch->ops.layer_line_buf_level_config) {
			hw_rch->ops.layer_line_buf_level_config(&hw_rch->hw);
		}

		ret = dpu_pre_color_commit(layer_info);
		dpu_check_and_return(ret, -1, "pre color cfg failed\n");
	}

	DPU_DEBUG("-\n");
	return 0;
}
