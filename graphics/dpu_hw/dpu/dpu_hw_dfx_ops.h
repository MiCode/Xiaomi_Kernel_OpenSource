/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (c) 2025-2025 XRing Technologies Co., Ltd.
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

#ifndef _DPU_HW_DFX_OPS_H_
#define _DPU_HW_DFX_OPS_H_

#include "dpu_hw_common.h"

/**
 * dpu_reg_snapshot - single register snapshot entry
 * @hw_blk: pointer to the mapped hardware block (e.g. &g_dpu_hw, &g_pctrl_hw)
 * @offset: register offset relative to hw_blk base
 * @value: register value captured in upper half
 */
struct dpu_reg_snapshot {
	struct dpu_hw_blk_reg_map *hw_blk;
	u32 offset;
	u32 value;
};


/**
 * dpu_hw_dfx_tc_enable - enable/disable TC function
 * @enable: true to enable, false to disable
 */
void dpu_hw_dfx_tc_enable(bool enable);

/**
 * dpu_hw_dfx_irq_enable - enable/disable DFX interrupt
 * @enable: true to enable, false to disable
 */
void dpu_hw_dfx_irq_enable(bool enable);

/**
 * dpu_hw_dfx_irq_clear - clear DFX interrupt status
 * @value: raw value to write into the IRQ clear register
 */
void dpu_hw_dfx_irq_clear(uint32_t value);

/**
 * dpu_hw_dfx_irq_dump - dump DFX irq info
 *
 * Return: raw dump value
 */
uint32_t dpu_hw_dfx_irq_dump(void);

/**
 * dpu_hw_dfx_irq_status - get current DFX irq status
 *
 * Return: raw irq status
 */
uint32_t dpu_hw_dfx_irq_status(void);

/**
 * dpu_hw_dfx_tc_waveform_complete - manual construct TC waveform
 * @offset: register offset
 * @value: completion value to write
 * @cnt: completion count
 */
void dpu_hw_dfx_tc_waveform_complete(uint32_t offset,
        uint32_t value, uint32_t cnt);

/**
 * dpu_hw_dfx_snapshot_capture - capture status registers snapshot
 * @snapshot: output pointer to snapshot array (static, no free needed)
 * @count: output pointer to snapshot count
 */
void dpu_hw_dfx_snapshot_capture(struct dpu_reg_snapshot **snapshot, u32 *count);
#endif
