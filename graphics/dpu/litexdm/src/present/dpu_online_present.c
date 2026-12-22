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

#include "dpu_present.h"
#include "dpu_comp_mgr.h"
#include "dpu_res_mgr.h"
#include "dpu_log.h"
#include "dpu_intr.h"

static bool check_frame_info(struct dpu_frame *frame)
{
	uint32_t i;

	dpu_check_and_return(!frame, false, "frame is null\n");
	if (frame->layer_nums >= MAX_LAYER_SUPPORT) {
		DPU_ERROR("layer num:%u more than max layer\n", frame->layer_nums);
		return false;
	}

	for (i = 0; i < frame->layer_nums; i++) {
		if (frame->layer_infos[i].chn_idx >= RCH_MAX) {
			DPU_ERROR("layer%u: chn_idx %u is invalid\n", i, frame->layer_infos[i].chn_idx);
			return false;
		}
	}

	return true;
}

static int wait_for_interrupt(struct dpu_hw_intr *hw_intr, uint32_t intr_id,
		const char *intr_name, uint32_t max_wait_ms,
		uint32_t *total_time)
{
	DPU_INFO("start loop %a intr\n", intr_name);
    for (uint32_t i = 0; i < max_wait_ms; i++) {
        dpu_mdelay(1);
        (*total_time)++;

        if (hw_intr->ops.status_get(&hw_intr->hw, intr_id)) {
            DPU_DEBUG("%s intr triggered\n", intr_name);
            hw_intr->ops.status_clear(&hw_intr->hw, intr_id);
            return 0;
        }
    }
    DPU_ERROR("wait %a intr timeout\n", intr_name);
    return -1;
}

static int32_t check_dpu_abnormal_intr(struct dpu_hw_intr *hw_intr,
		const char *intr_name, uint32_t id)
{
	if (id == INTR_TOTAL_HW_IRQ_NUM) {
		DPU_INFO("ignore invalid intr id\n");
		return 0;
	}

    if (hw_intr->ops.status_get(&hw_intr->hw, id)) {
        DPU_ERROR("%a intr detected\n", intr_name);
        // dpu_scene_ctl_clear(comp);
        hw_intr->ops.status_clear(&hw_intr->hw, id);
		return -1;
    }
	return 0;
}

static int32_t check_abnormal_interrupt(struct composer *comp)
{
    struct dsi_intr_state *intr_state = comp->pinfo->dsi_intr_state;
    struct dpu_hw_intr *hw_intr = comp->hw_intr;
	struct dpu_hw_rch *hw_rch;
	int32_t ret = 0;
	int32_t i;

	for (i = 0; i < RCH_MAX; i++) {
		hw_rch = comp->rch_hw_blk[i];

		if (!hw_rch)
			continue;

		uint32_t value = hw_rch->ops.dbg_irq_dump(&hw_rch->hw);
		hw_rch->ops.dbg_irq_clear(&hw_rch->hw);

		/* left, right layer afbc dec err */
		if (value & (BIT(14) | BIT(15))) {
			DPU_ERROR("rch%d afbc dec err!\n", i);
			ret = -1;
		}
	}

	if (check_dpu_abnormal_intr(hw_intr, "underflow", intr_state->underflow_id) ||
		check_dpu_abnormal_intr(hw_intr, "wait_tout", intr_state->wait_tout_id)) {
		DPU_ERROR("start clear scene ctl!\n");

		ret = -1;
		dpu_scene_ctl_clear(comp);
	}

	DPU_INFO("-\n");
	return ret;
}

static int32_t wait_end_of_frame(struct composer *comp, struct dpu_frame *frame)
{
    if (!comp->hw_intr || !comp->pinfo || !comp->pinfo->dsi_intr_state) {
        DPU_ERROR("Invalid parameters\n");
        return -1;
    }

    struct dsi_intr_state *intr_state = comp->pinfo->dsi_intr_state;
    struct dpu_hw_intr *hw_intr = comp->hw_intr;
    uint32_t total_time = 0;
    int32_t result = -1;

    DPU_INFO("+\n");

    if (wait_for_interrupt(hw_intr, intr_state->cfg_rdy_clr_id, "cfg_rdy_clr",
                          WAIT_INTR_TRIGGER_MAX_MS, &total_time) < 0) {
        goto log_and_exit;
    }

    if (wait_for_interrupt(hw_intr, intr_state->eof_id, "eof",
                          WAIT_INTR_TRIGGER_MAX_MS, &total_time) < 0) {
        goto log_and_exit;
    }

	if (check_abnormal_interrupt(comp)) {
		goto log_and_exit;
	}

    result = 0;

log_and_exit:
	DPU_INFO("present frame%d %a, used %dms\r\n", frame->frame_no,
			(result == 0) ? "success" : "fail", total_time);
    return result;
}

int32_t dpu_online_present(struct composer *comp, struct dpu_frame *frame)
{
	uint32_t ret;

	DPU_DEBUG("+\n");
	dpu_check_and_return(!comp, -1, "comp is null\n");
	dpu_check_and_return(!check_frame_info(frame), -1, "check frame info fail\n");

	dpu_irq_init(comp);

	ret = dpu_rch_cfg(comp, frame);
	dpu_check_and_return(ret, -1, "dpu_rch_cfg failed\n");

	ret = dpu_mixer_cfg(comp, frame);
	dpu_check_and_return(ret, -1, "dpu_mixer_cfg failed\n");

	ret = dpu_post_pipe_top_cfg(comp);
	dpu_check_and_return(ret, -1, "dpu_post_pipe_top_cfg failed\n");

	/* Attention : last step must be scene ctl cfg */
	ret = dpu_scene_ctl_cfg(comp, frame);
	dpu_check_and_return(ret, -1, "dpu_scene_ctl_cfg failed\n");

	ret = wait_end_of_frame(comp, frame);
	if (ret) {
		DPU_ERROR("wait_end_of_frame fail\n");
		goto err;
	}

err:
	dpu_irq_deinit(comp);
	DPU_DEBUG("-\n");
	return ret;
}
