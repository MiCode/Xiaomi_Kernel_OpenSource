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

#ifndef _DPU_HW_LPCTRL_H_
#define _DPU_HW_LPCTRL_H_

#include "dpu_hw_parser.h"
#include "dpu_hw_common.h"
#include "dpu_hw_lpctrl_ops.h"

/**
 * dpu_hw_lpctrl_ops - the virtual function table of lpctrl class
 */
struct dpu_hw_lpctrl_ops {
	/**
	 * dvfs_clr - dvfs software clear
	 * @hw: the lpctrl hardware pointer
	 */
	void (*dvfs_clr)(struct dpu_hw_blk *hw);

	/**
	 * dvfs_intr_clr - dvfs interrupt clear
	 * @hw: the lpctrl hardware pointer
	 */
	void (*dvfs_intr_clr)(struct dpu_hw_blk *hw);

	/**
	 * dvfs_intr_enable - enable dvfs interrupt
	 * @hw: the lpctrl hardware pointer
	 */
	void (*dvfs_intr_enable)(struct dpu_hw_blk *hw);

	/**
	 * dvfs_intr_disable - disable dvfs interrupt
	 * @hw: the lpctrl hardware pointer
	 */
	void (*dvfs_intr_disable)(struct dpu_hw_blk *hw);

	/**
	 * dvfs_status_dump - dump hw dvfs status
	 * @hw: the lpctrl hardware pointer
	 */
	void (*dvfs_status_dump)(struct dpu_hw_blk *hw);

	/**
	 * dvfs_enable - enable dpu dvfs
	 * @hw: the lpctrl hardware pointer
	 * @tmg_idx: the tmg index to enable dvfs
	 *
	 * Return: 0 success, others failed
	 */
	int (*dvfs_enable)(struct dpu_hw_blk *hw, uint8_t tmg_idx);

	/**
	 * dvfs_disable - disable dpu dvfs
	 * @hw: the lpctrl hardware pointer
	 *
	 * Return: 0 success, others failed
	 */
	int (*dvfs_disable)(struct dpu_hw_blk *hw);

	/**
	 * doze_enable - enable doze
	 * @hw: the lpctrl hardware pointer
	 * @enable: true to enable, false to disable
	 */
	void (*doze_cfg)(struct dpu_hw_blk *hw, bool enable);

	/**
	 * gpc_lpctrl_init - enable tmg_x and config selection signal
	 * @hw: the lpctrl hardware pointer
	 * @tmg_x: idex of tmg used
	 * @sel: selection signal
	 */
	void (*gpc_lpctrl_init)(struct dpu_hw_blk *hw, u32 tmg_x, bool sel);

	/**
	 * sram_lp_ip_en - config sram lp ip en
	 * @hw: the lpctrl hardware pointer
	 * @value: the value to write
	 */
	void (*sram_lp_ip_en)(struct dpu_hw_blk *hw, u32 value);

	/**
	 * sram_lp_config - config sram lp
	 * @hw: the lpctrl hardware pointer
	 * @enable: true to enable sram_lpctrl, false to disable sram_lpctrl
	 */
	void (*sram_lp_config)(struct dpu_hw_blk *hw, bool enable);
};

/**
 * dpu_hw_lpctrl - lpctrl hardware object
 * @hw: the lpctrl hardware info
 * @blk_cap: the lpctrl hardware resource and capability
 * @ops: the lpctrl function table
 */
struct dpu_hw_lpctrl {
	struct dpu_hw_blk hw;
	const struct dpu_hw_base *blk_cap;

	struct dpu_hw_lpctrl_ops ops;
};

static inline struct dpu_hw_lpctrl *to_dpu_hw_lpctrl(struct dpu_hw_blk *hw)
{
	return container_of(hw, struct dpu_hw_lpctrl, hw);
}

/**
 * dpu_hw_lpctrl_init - init lpctrl hw block with its capability
 * @base: the lpctrl capability pointer
 * @base_mem: dpu base memory info
 *
 * Return: valid hw block pointer on success, error pointer on failure
 */
struct dpu_hw_blk *dpu_hw_lpctrl_init(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem);

/**
 * dpu_hw_lpctrl_deinit - deinit lpctrl hw block with base hw block pointer
 * @hw: base hw block pointer
 */
void dpu_hw_lpctrl_deinit(struct dpu_hw_blk *hw);

#endif
