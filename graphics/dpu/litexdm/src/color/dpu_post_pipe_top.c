// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2023-2024 XRing Technologies Co., Ltd.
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

#include "dpu_res_mgr.h"
#include "dpu_comp_mgr.h"
#include "dpu_log.h"

enum pack_data_format dsi_pack_fmt_get(uint32_t pack_format)
{
	switch (pack_format) {
	case 10:
		return POSTPIPE_PACK_FMT_SPR101010;
	case 8:
		return POSTPIPE_PACK_FMT_SPR888;
	default:
		DPU_DEBUG("by default with dsc byte\n");
		return POSTPIPE_PACK_FMT_DSC_BYTE;
	}
}

int dpu_post_pipe_top_cfg(struct composer *comp)
{
	struct post_pipe_cfg cfg = {0};
	struct post_pipe_debug_ctrl *debug_ctrl = &cfg.debug_ctrl;
	uint32_t conn_id;
	uint32_t port_mask;

	dpu_check_and_return(!comp, -1, "comp is null\n");

	conn_id = get_conn_id_from_scene_id(comp->scene_id);

	if (is_dsi_connector(comp->scene_id)) {
		cfg.port0_sel = TMG_NONE;
		cfg.port1_sel = TMG_NONE;
		debug_ctrl->crc_en = DPU_POSTPIPE_CRC_EN;
		debug_ctrl->inspect_en = false;
		debug_ctrl->split_en = comp->pinfo->dual_port;
		port_mask = comp->pinfo->port_mask;

		/* for postpipe1 only port0_sel is meaningful */
		if ((port_mask & BIT(TMG0_DSI)) && (port_mask & BIT(TMG1_DSI))) {
			cfg.port0_sel = TMG0_DSI;
			cfg.port1_sel = TMG1_DSI;
			cfg.sbs_mode = true;
		} else if (port_mask & BIT(TMG0_DSI)) {
			cfg.port0_sel = TMG0_DSI;
		} else if (port_mask & BIT(TMG1_DSI)) {
			cfg.port0_sel = TMG1_DSI;
		}

		cfg.pack_format = POSTPIPE_PACK_FMT_RGB888;

		if (comp->hw_dsc && comp->dsc_cfg.valid) {
			cfg.pack_format = dsi_pack_fmt_get(comp->pinfo->spr_pack_format);
			cfg.dsc_cfg.dsc_port0_en = (cfg.port0_sel == TMG_NONE) ? false : true;
			cfg.dsc_cfg.dsc_port1_en = (cfg.port1_sel == TMG_NONE) ? false : true;
		}

		cfg.debug_ctrl.outctrl_hsize = comp->pinfo->xres;
		cfg.debug_ctrl.outctrl_vsize = comp->pinfo->yres;
		cfg.dsc_crossbar_cfg.dsc_port_type = DSC0_PORT0;
		cfg.dsc_cfg.valid = comp->dsc_cfg.valid;
		cfg.debug_ctrl.crossbar_en = true;
		dpu_outctrl_config(comp, &cfg);
	}

	return 0;
}

uint32_t dpu_post_pipe_top_crc_read(struct composer *comp)
{
	struct dpu_hw_post_pipe_top *hw_post_pipe_top = NULL;
	struct dpu_hw_blk *hw_blk;
	bool dsc_en;

	dpu_check_and_return(!comp, -1, "comp is null\n");

	hw_blk = get_hw_blk(BLK_POST_PIPE_TOP, comp->id);
	dpu_check_and_return(!hw_blk, -1, "get postpipe top blk failed\n");

	hw_post_pipe_top = to_dpu_hw_post_pipe_top(hw_blk);
	dpu_check_and_return(!hw_post_pipe_top, -1, "hw_post_pipe_top is null\n");
	comp->postpq.hw_post_pipe_top = hw_post_pipe_top;

	dsc_en = comp->dsc_cfg.valid;
	return hw_post_pipe_top->ops.crc_dump(&hw_post_pipe_top->hw, dsc_en);
}
