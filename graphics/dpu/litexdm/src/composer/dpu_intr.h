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
#ifndef _DPU_INTR_H_
#define _DPU_INTR_H_

#define WAIT_INTR_TRIGGER_MAX_MS 1000

struct composer;

/**
 * dsi_intr_state - the dsi interrupt state
 * @eof_id: the interrupt id of frame timging eof
 * @vsync_id: the interrupt id of frame timging vsync
 * @vstart_id: the interrupt id of frame timging vstart
 * @underflow_id: the interrupt id of frame timging underflow
 * @wait_tout_id: the interrupt id of frame timging wait tout
 * @cfg_rdy_clr_id: the interrupt id of frame config ready clear
 */
struct dsi_intr_state {
	uint32_t eof_id;
	uint32_t vsync_id;
	uint32_t vstart_id;
	uint32_t underflow_id;
	uint32_t wait_tout_id;
	uint32_t cfg_rdy_clr_id;
};

/**
 * wb_intr_state - the wb interrupt state
 * @wb_overflow_intr_id: the interrupt id of wb overflow
 * @pipe_intr_id: the interrupt id of wb pipe
 * @wb_intr_id: the interrupt id of wb frame done
 */
struct wb_intr_state {
	uint32_t wb_overflow_intr_id;
	uint32_t pipe_intr_id;
	uint32_t wb_intr_id;
};

void dpu_irq_init(struct composer *comp);
void dpu_irq_deinit(struct composer *comp);
#endif
