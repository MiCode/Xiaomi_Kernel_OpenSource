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


#include "dpu_common_info.h"
#include "dpu_hw_intr_ops.h"
#include "dpu_hw_common.h"
#include "dpu_comp_mgr.h"
#include "dpu_hw_intr.h"
#include "dpu_res_mgr.h"
#include "dpu_format.h"
#include "dpu_hw_cap.h"
#include "dpu_log.h"


static int dpu_interrupt_register(struct composer *comp, uint32_t intr_id)
{
	enum dpu_intr_type intr_type;
	struct dpu_hw_intr *hw_intr;
	struct dpu_hw_blk *hw_blk;

	DPU_DEBUG("intr_id = %d\n", intr_id);

	intr_type = dpu_interrupt_id_to_type(intr_id);
	DPU_DEBUG("intr_type: %d\n", intr_type);
	if (intr_type >= DPU_INTR_TYPE_MAX) {
		DPU_ERROR("failed to get interrupt type\n");
		return -EINVAL;
	}

	hw_blk = get_hw_blk(BLK_DPU_INTR, DPU_INTR_0);
	if(hw_blk == NULL) {
		DPU_ERROR("hw_blk is null\n");
		return -EINVAL;
	}

	hw_intr = to_dpu_hw_intr(hw_blk);
	comp->hw_intr = hw_intr;
	hw_intr->ops.status_clear(&hw_intr->hw, intr_id);
	hw_intr->ops.enable(&hw_intr->hw, intr_id, true);

	return 0;
}

static void dpu_interrupt_unregister(struct composer *comp, uint32_t intr_id)
{
	enum dpu_intr_type intr_type;
	struct dpu_hw_intr *hw_intr;

	DPU_DEBUG("intr_id = %d\n", intr_id);
	intr_type = dpu_interrupt_id_to_type(intr_id);
	if (intr_type >= DPU_INTR_TYPE_MAX) {
		DPU_ERROR("failed to get interrupt type\n");
		return;
	}

	hw_intr = comp->hw_intr;
	dpu_check_and_no_retval(!hw_intr, "hw_intr is null\n");

	hw_intr->ops.enable(&hw_intr->hw, intr_id, false);
}

static int dsi_interrupt_register(struct composer *comp, uint32_t intr_type)
{
	struct dpu_panel_info *pinfo;
	struct dsi_intr_state *intr_state;
	uint32_t pipe_id;
	int ret;

	pinfo = comp->pinfo;
	dpu_check_and_return(!pinfo, -EINVAL, "pinfo is null\n");

	intr_state = dpu_mem_alloc(sizeof(struct dsi_intr_state));
	dpu_check_and_return(!intr_state, -EINVAL, "dsi intr_state is null\n");
	pinfo->dsi_intr_state = intr_state;

	pipe_id = comp->id;
	intr_state->eof_id = dpu_hw_intr_id_get(INTR_FRM_TIMING_EOF, pipe_id);
	intr_state->vsync_id =dpu_hw_intr_id_get(INTR_FRM_TIMING_VSYNC, pipe_id);
	intr_state->vstart_id = dpu_hw_intr_id_get(INTR_FRM_TIMING_VACTIVE_START, pipe_id);
	intr_state->underflow_id = dpu_hw_intr_id_get(INTR_FRM_TIMING_UNDERFLOW, pipe_id);
	intr_state->wait_tout_id = dpu_hw_intr_id_get(INTR_FRM_TIMING_WAIT_TOUT, pipe_id);
	intr_state->cfg_rdy_clr_id = dpu_hw_intr_id_get(INTR_FRM_TIMING_CFG_RDY, pipe_id);

	ret = dpu_interrupt_register(comp, intr_state->cfg_rdy_clr_id);
	if (ret) {
		DPU_ERROR("failed to register cfg_rdy_clr, ret %d\n", ret);
		goto err_cfg_rdy_clr;
	}

	ret = dpu_interrupt_register(comp, intr_state->eof_id);
	if (ret) {
		DPU_ERROR("failed to register eof, ret %d\n", ret);
		goto err_eof;
	}

	ret = dpu_interrupt_register(comp, intr_state->vsync_id);
	if (ret) {
		DPU_ERROR("failed to register vsync, ret %d\n", ret);
		goto err_vsync;
	}

	ret = dpu_interrupt_register(comp, intr_state->vstart_id);
	if (ret) {
		DPU_ERROR("failed to register vactive start, ret %d\n", ret);
		goto err_vact_start;
	}

	ret = dpu_interrupt_register(comp, intr_state->underflow_id);
	if (ret) {
		DPU_ERROR("failed to register timing underflow, ret %d\n", ret);
		goto err_frm_timing_underflow;
	}

	if (intr_state->wait_tout_id < INTR_TOTAL_HW_IRQ_NUM) {
		ret = dpu_interrupt_register(comp, intr_state->wait_tout_id);
		if (ret) {
			DPU_ERROR("failed to register timing wait_tout, ret %d\n", ret);
			goto err_frm_timing_wtout;
		}
	}

	return 0;
err_frm_timing_wtout:
	dpu_interrupt_unregister(comp, intr_state->underflow_id);
err_frm_timing_underflow:
	dpu_interrupt_unregister(comp, intr_state->vstart_id);
err_vact_start:
	dpu_interrupt_unregister(comp, intr_state->vsync_id);
err_vsync:
	dpu_interrupt_unregister(comp, intr_state->eof_id);
err_eof:
	dpu_interrupt_unregister(comp, intr_state->cfg_rdy_clr_id);
err_cfg_rdy_clr:
	return ret;
}

static void dsi_interrupt_unregister(struct composer *comp, uint32_t intr_type)
{
	struct dpu_panel_info *pinfo;
	struct dsi_intr_state *intr_state;

	pinfo = comp->pinfo;
	dpu_check_and_no_retval(!pinfo, "pinfo is null\n");

	intr_state = pinfo->dsi_intr_state;
	dpu_check_and_no_retval(!intr_state, "intr_state is null\n");

	if (intr_state->wait_tout_id < INTR_TOTAL_HW_IRQ_NUM) {
		dpu_interrupt_unregister(comp, intr_state->wait_tout_id);
	}
	dpu_interrupt_unregister(comp, intr_state->underflow_id);
	dpu_interrupt_unregister(comp, intr_state->vstart_id);
	dpu_interrupt_unregister(comp, intr_state->vsync_id);
	dpu_interrupt_unregister(comp, intr_state->eof_id);
	dpu_interrupt_unregister(comp, intr_state->cfg_rdy_clr_id);

	dpu_mem_free(intr_state);
}

static int dpu_wb_interrupt_register(struct composer *comp, uint32_t type)
{
	struct dpu_panel_info *pinfo;
	struct wb_intr_state *intr_state;
	struct dpu_hw_blk *hw_blk;
	struct dpu_hw_wb *hw_wb;
	uint32_t conn_id;
	uint32_t wb_id;
	int ret = -EINVAL;

	conn_id = get_conn_id_from_scene_id(comp->scene_id);
	wb_id = (conn_id == CONNECTOR_WB0) ? 0 : 1;

	hw_blk = get_hw_blk(BLK_WB, wb_id);
	hw_wb = to_dpu_hw_wb(hw_blk);
	if (!hw_wb) {
		DPU_ERROR("hw_wb is null\n");
		goto err_wb_done;
	}

	pinfo = comp->pinfo;
	dpu_check_and_return(!pinfo, -EINVAL, "pinfo is null\n");

	intr_state = dpu_mem_alloc(sizeof(struct wb_intr_state));
	dpu_check_and_return(!intr_state, -EINVAL, "wb intr_state is null\n");
	pinfo->wb_intr_state = intr_state;

	ret = dpu_wb_intr_id_get(hw_wb->hw.blk_id, type, &intr_state->wb_intr_id);
	if (ret) {
		DPU_ERROR("failed to get wb interrupt id\n");
		return -EINVAL;
	}

	ret = dpu_interrupt_register(comp, intr_state->wb_intr_id);
	if (ret) {
		DPU_ERROR("failed to register wb-done interrupt, ret %d\n",ret);
		goto err_wb_done;
	}

	return 0;

err_wb_done:
	return ret;
}

static void dpu_wb_interrupt_unregister(struct composer *comp, uint32_t type)
{
	struct dpu_panel_info *pinfo;
	struct wb_intr_state *intr_state;

	pinfo = comp->pinfo;
	dpu_check_and_no_retval(!pinfo, "pinfo is null\n");
	dpu_check_and_no_retval(!pinfo->wb_intr_state,
			"wb pinfo->wb_intr_state is null\n");

	intr_state = pinfo->wb_intr_state;

	dpu_interrupt_unregister(comp, intr_state->wb_intr_id);
	dpu_mem_free(intr_state);
}

void dpu_irq_init(struct composer *comp)
{
	struct dpu_hw_mixer *hw_mixer;
	uint32_t intr_type;

	DPU_DEBUG("+\n");
	dpu_check_and_no_retval(!comp, "comp is null\n");

	hw_mixer = comp->hw_mixer;

	dpu_irq_type_get(hw_mixer->hw.blk_id, &intr_type);
	if (is_dsi_connector(comp->scene_id)) {
		if (intr_type > DPU_INTR_SCENE_MAX) {
			DPU_ERROR("invalid interrupt type(%d) for dsi\n",
					intr_type);
			return;
		}

		dsi_interrupt_register(comp, intr_type);
	} else {
		if (intr_type > DPU_INTR_SCENE_MAX) {
			DPU_ERROR("invalid interrupt type(%d) for wb\n",
					intr_type);
			return;
		}
		dpu_wb_interrupt_register(comp, intr_type);
	}

	DPU_DEBUG("-\n");
}

void dpu_irq_deinit(struct composer *comp)
{
	struct dpu_hw_mixer *hw_mixer;
	uint32_t intr_type;

	DPU_DEBUG("+\n");
	dpu_check_and_no_retval(!comp, "comp is null\n");

	hw_mixer = comp->hw_mixer;

	dpu_irq_type_get(hw_mixer->hw.blk_id, &intr_type);
	if (is_dsi_connector(comp->scene_id)) {
		if (intr_type > DPU_INTR_SCENE1) {
			DPU_ERROR("invalid interrupt type(%d) for dsi\n",
					intr_type);
			return;
		}
		dsi_interrupt_unregister(comp, intr_type);
	} else {
		if (intr_type > DPU_INTR_SCENE2) {
			DPU_ERROR("invalid interrupt type(%d) for wb\n",
					intr_type);
			return;
		}
		dpu_wb_interrupt_unregister(comp, intr_type);
	}

	DPU_DEBUG("-\n");
}
