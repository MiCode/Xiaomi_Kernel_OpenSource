/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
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
/* Copyright (c) 2015-2018, The Linux Foundation. All rights reserved. */

#ifndef _DPU_HW_DFX_H_
#define _DPU_HW_DFX_H_

#include "dpu_hw_parser.h"
#include "dpu_hw_common.h"
#include "dpu_hw_dfx_ops.h"

/**
 * dpu_hw_dfx_ops - the virtual function table of dfx class
 */
struct dpu_hw_dfx_ops {
	/**
	 * tc_cfg - init tc depended on input file
	 * @f: the file pointer
	 */
	void (*tc_cfg)(struct file *f);

	/**
	 * tc_enable - enable tc
	 * @enable: enable or disable tc
	 */
	void (*tc_enable)(bool enable);

	/**
	 * tc_dump - dump sram to file
	 * @sram_f: the sram file pointer
	 * @reg_f: the reg file pointer
	 */
	void (*tc_dump)(struct file *sram_f, struct file *reg_f);

	/**
	 * dpu_reg_dump - dump dpu regs to file (preload + shadow)
	 * @f_preload: the file pointer to save preload regs
	 * @f_shadow: the file pointer to save shadow regs
	 * @hw: hardware of dfx
	 * @id: the index of scene ctrl, used to select tmg
	 */
	void (*dpu_reg_dump)(struct file *f_preload, struct file *f_shadow,
			struct dpu_hw_blk *hw, int id);

	/**
	 * irq_enable - unmask dfx irq
	 * @enable: mask or unmask the irq
	 */
	void (*irq_enable)(bool enable);

	/**
	 * irq_clear - clear dfx irq
	 * @value: tc intr clear value
	 */
	void (*irq_clear)(uint32_t value);

	/**
	 * irq_dump - dump dfx irq raw status
	 *
	 * Returns: the value of dfx irq raw status
	 */
	u32 (*irq_dump)(void);

	/**
	 * irq_status - read dfx irq status
	 *
	 * Returns: the value of dfx irq status
	 */
	u32 (*irq_status)(void);

	/**
	 * tc_wave_complete - complete waveform in some scene
	 * @offset: the sram file pointer
	 * @value: the reg file pointer
	 * @cnt: write cnt each frame
	 */
	void (*tc_wave_complete)(uint32_t offset,
		uint32_t value, uint32_t cnt);

	/**
	 * snapshot_capture - capture status registers snapshot
	 * @snapshot: output pointer to snapshot array (static, no free needed)
	 * @count: output pointer to snapshot count
	 */
	void (*snapshot_capture)(struct dpu_reg_snapshot **snapshot, u32 *count);
};

/**
 * dpu_hw_dfx - dfx hardware object
 * @hw: the dfx hardware info
 * @blk_cap: the dfx hardware resource and capability
 * @ops: the dfx function table
 */
struct dpu_hw_dfx {
	struct dpu_hw_blk hw;
	const struct dpu_hw_base *blk_cap;

	struct dpu_hw_dfx_ops ops;
};

static inline struct dpu_hw_dfx *to_dpu_hw_dfx(
		struct dpu_hw_blk *hw)
{
	return container_of(hw, struct dpu_hw_dfx, hw);
}

/**
 * dpu_hw_dfx_init - init one dfx hw block with its capability
 * @base: the dfx capability pointer to indicate the capability
 * @base_mem: dpu base memory info
 *
 * Return: valid hw block pointer on success, error pointer on failure
 */
struct dpu_hw_blk *dpu_hw_dfx_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem);

/**
 * dpu_hw_dfx_deinit - deinit one dfx hw block with
 *						   base hw block pointer
 * @hw: base hw block pointer
 */
void dpu_hw_dfx_deinit(struct dpu_hw_blk *hw);

#endif /* _DPU_HW_DFX_H_ */
