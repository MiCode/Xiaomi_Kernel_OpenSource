/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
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

#ifndef _DSI_TMG_HW_H_
#define _DSI_TMG_HW_H_

#include <linux/platform_device.h>

#include "dsi_hw_tmg_ops.h"
#include "dpu_reg_ops.h"
#include "dpu_hw_dsi.h"
#include "dsi_hw_tmg.h"

struct dsi_tmg_hw;

struct dsi_tmg_hw_ops {
	/**
	 * init - the initialized callback of timing generator
	 * @hw: the tmg hw blk
	 * @tmg_hw: the pointer of timing generator
	 * @cfg: the config data pointer of timing generator
	 */
	void (*init)(struct dpu_hw_blk *hw, struct dsi_tmg_cfg *cfg);

	/**
	 * enable - enable the timing generator
	 * @tmg: the pointer of timing generator
	 * @hw: the tmg hw blk
	 */
	void (*enable)(struct dpu_hw_blk *hw);

	/**
	 * disable - disable the timing generator
	 * @tmg: the pointer of timing generator
	 * @hw: the tmg hw blk
	 */
	void (*disable)(struct dpu_hw_blk *hw);

	/**
	 * ulps_enter - enter the ulps mode（only for video mode）
	 * @hw: the tmg hw blk
	 * @cfg: the config data pointer of timing generator
	 *
	 * Return: 0 on success or a negative number on failure.
	 */
	int (*ulps_enter)(struct dpu_hw_blk *hw, struct dsi_tmg_cfg *cfg);

	/**
	 * ulps_exit - exit the ulps mode（only for video mode）
	 * @hw: the tmg hw blk
	 *
	 * Return: 0 on success or a negative number on failure.
	 */
	int (*ulps_exit)(struct dpu_hw_blk *hw, u8 flag);

	/**
	 * timing_setup - set timing for timing generator
	 * @hw: the tmg hw blk
	 * @tmg: the pointer of timing generator
	 * @cfg: the config data pointer of timing generator
	 */
	void (*timing_setup)(struct dpu_hw_blk *hw, struct dsi_tmg_cfg *cfg);

	/**
	 * partial_update - update frame parameters
	 * @hw: the tmg hw blk
	 * @tmg: the pointer of timing generator
	 * @cfg: the config data pointer of timing generator
	 */
	void (*partial_update)(struct dpu_hw_blk *hw, struct dsi_tmg_cfg *cfg);

	/**
	 * frame_update - update tmg parameters
	 * @hw: the tmg hw blk
	 * @tmg: the pointer of timing generator
	 * @cfg: the config data pointer of timing generator
	 */
	void (*frame_update)(struct dpu_hw_blk *hw, struct dsi_tmg_cfg *cfg);

	/**
	 * timestamp_get - get tmg time stamp
	 * @hw: the pointer of tmg hw block
	 */
	u64 (*timestamp_get)(struct dpu_hw_blk *hw);

	/**
	 * dyn_freq_update - update tmg timing for dynamic frequency
	 * @hw: the pointer of tmg hw block
	 * @cfg: the config data pointer of timing generator
	 */
	void (*dyn_freq_update)(struct dpu_hw_blk *hw, struct dsi_tmg_cfg *cfg);

	/**
	 * doze_enable - enable dpu doze(lowpower feature on tmg)
	 * @hw: the pointer of tmg hw block
	 */
	void (*doze_enable)(struct dpu_hw_blk *hw);

	/**
	 * status_dump - dump tmg debug information
	 * @hw: the pointer of tmg hw block
	 */
	uint32_t (*status_dump)(struct dpu_hw_blk *hw);

	/**
	 * debugv_status - check tmg debug_v information
	 * @hw: the pointer of tmg hw block
	 */
	bool (*debugv_status)(struct dpu_hw_blk *hw);

	/**
	 * obuf_status_dump - dump obuf debug information
	 * @hw: the pointer of obuf hw block
	 */
	void (*obuf_status_dump)(struct dpu_hw_blk *hw);

	/**
	 * deep_lp11_en - enable deep lp11 function
	 * @hw: the pointer of tmg hw block
	 * @enable: enable or disable deep lp11 function
	 */
	void (*deep_lp11_en)(struct dpu_hw_blk *hw, bool enable);

	/**
	 * suspend_set - set suspend function
	 * @hw: the pointer of tmg hw block
	 * @enable: enable or disable suspend function
	 */
	void (*suspend_set)(struct dpu_hw_blk *hw, u8 enable);

	/**
	 * at_once_update - update tmg at once config,
	 * the at_once should triggerd after config ready.
	 *
	 * @hw: hardware resource of tmg
	 * @cfg: dsi tmg config
	 *
	 * Return: 0 on success or a negative number on failure.
	 */
	int (*at_once_update)(struct dpu_hw_blk *hw, struct dsi_tmg_cfg *cfg);

	/**
	 * ipi_hsync_set - set ipi hsync function
	 * @hw: the pointer of tmg hw block
	 * @cfg: the config data pointer of timing generator
	 */
	void (*ipi_hsync_set)(struct dpu_hw_blk *hw, struct dsi_tmg_cfg *cfg);

	/**
	 * ipi_hsync_get - get ipi hsync function
	 * @hw: the pointer of tmg hw block
	 */
	uint32_t (*ipi_hsync_get)(struct dpu_hw_blk *hw);

	/**
	 * tmg_crc_enable - enable tmg0 crc function
	 * @hw: the pointer of tmg hw block
	 */
	void (*tmg_crc_enable)(struct dpu_hw_blk *hw);

	/**
	 * tmg0_crc_get - get tmg0 crc value
	 * @hw: the pointer of tmg hw block
	 * @out：crc val output
	 */
	void (*tmg_crc_get)(struct dpu_hw_blk *hw, struct dsi_tmg_crc *out);

	/**
	 * te_det_sel_force_update - force update TE detect selection
	 * @hw: the pointer of tmg hw block
	 * @te_sel: TE source selection enum
	 */
	void (*te_det_sel_force_update)(struct dpu_hw_blk *hw, enum dsi_tmg_te_source te_sel);
};

/**
 * dsi_tmg_hw - tmg hardware abstraction
 * @hw_blk: the tmg hw blk
 * @obuf_hw_blk: the obuf hw blk
 * @ops: tmg hw operation functions
 */
struct dsi_tmg_hw {
	struct dpu_hw_blk hw_blk;
	struct dpu_hw_blk obuf_hw_blk;
	struct dsi_tmg_hw_ops ops;
};

int dsi_tmg_hw_parse(struct platform_device *pdev,
		struct device_node *np, struct dsi_tmg_hw *tmg_hw);

int dsi_obuf_hw_parse(struct platform_device *pdev,
		struct device_node *np, struct dsi_tmg_hw *tmg_hw);

#endif
