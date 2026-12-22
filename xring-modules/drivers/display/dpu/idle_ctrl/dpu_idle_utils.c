// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2023-2025 XiaoMi, Inc.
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

#include "dpu_intr_core.h"
#include "dpu_idle_utils.h"

void dpu_irq_clear(struct dpu_idle_ctx *idle_ctx, enum dpu_intr_id intr_id)
{
	struct dpu_hw_intr *hw_intr;

	if (!idle_ctx) {
		IDLE_ERROR("idle_ctx is null\n");
		return;
	}

	hw_intr = idle_ctx->intr_ctx->hw_intr;
	hw_intr->ops.status_clear(&hw_intr->hw, intr_id);
}

int dpu_wait_irq_signal(struct dpu_idle_ctx *idle_ctx, u32 timeout_ms, enum dpu_intr_id intr_id)
{
	bool is_triggered = false;
	u32 timeout_count = timeout_ms;
	struct dpu_hw_intr *hw_intr;

	if (!idle_ctx) {
		IDLE_ERROR("idle_ctx is null\n");
		return -EINVAL;
	}

	hw_intr = idle_ctx->intr_ctx->hw_intr;
	while (!is_triggered && (timeout_count > 0)) {
		usleep_range(900, 1100);
		is_triggered = hw_intr->ops.raw_get(&hw_intr->hw, intr_id);
		if (is_triggered) {
			hw_intr->ops.status_clear(&hw_intr->hw, intr_id);
			break;
		}

		timeout_count--;
	}
	if (timeout_count == 0)
		return -EAGAIN;

	IDLE_DEBUG("wait intr:%d use %u ms\n", intr_id, timeout_ms - timeout_count);
	return 0;
}
