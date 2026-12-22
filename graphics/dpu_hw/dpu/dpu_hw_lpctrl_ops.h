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

#ifndef _DPU_HW_LPCTRL_OPS_H_
#define _DPU_HW_LPCTRL_OPS_H_

#include "dpu_hw_common.h"
#include "dpu_reg_ops.h"
#include "dsi_hw_tmg.h"

/**
 * dpu_hw_lpctrl_dvfs_status_dump - dump dpu_dvfs status
 * @hw: the lpctrl hardware pointer
 */
void dpu_hw_lpctrl_dvfs_status_dump(struct dpu_hw_blk *hw);

/**
 * dpu_hw_lpctrl_dvfs_clr - dvfs software clear
 * @hw: the lpctrl hardware pointer
 */
void dpu_hw_lpctrl_dvfs_clr(struct dpu_hw_blk *hw);

/**
 * dpu_hw_lpctrl_dvfs_intr_clr - dvfs interrupt clear
 * @hw: the lpctrl hardware pointer
 */
void dpu_hw_lpctrl_dvfs_intr_clr(struct dpu_hw_blk *hw);

/**
 * dpu_hw_lpctrl_dvfs_intr_enable - enable dvfs interrupt
 * @hw: the lpctrl hardware pointer
 */
void dpu_hw_lpctrl_dvfs_intr_enable(struct dpu_hw_blk *hw);

/**
 * dpu_hw_lpctrl_dvfs_intr_disable - disable dvfs interrupt
 * @hw: the lpctrl hardware pointer
 */
void dpu_hw_lpctrl_dvfs_intr_disable(struct dpu_hw_blk *hw);

/**
 * dpu_hw_lpctrl_dvfs_enable - enable dvfs
 * @hw: the lpctrl hardware pointer
 * @tmg_idx: the tmg index to enable dvfs
 *
 * return: 0 if success, otherwise error code
 */
int dpu_hw_lpctrl_dvfs_enable(struct dpu_hw_blk *hw, uint8_t tmg_idx);

/**
 * dpu_hw_lpctrl_dvfs_disable - disable dvfs
 * @hw: the lpctrl hardware pointer
 *
 * return: 0 if success, otherwise error code
 */
int dpu_hw_lpctrl_dvfs_disable(struct dpu_hw_blk *hw);

/**
 * doze_cfg - config doze
 * @hw: the lpctrl hardware pointer
 * @enable: true to enable doze, false to disable doze
 */
void dpu_hw_lpctrl_doze_cfg(struct dpu_hw_blk *hw, bool enable);

/**
 * gpc_lpctrl_init - enable tmg_x and config selection signal
 * @hw: the lpctrl hardware pointer
 * @tmg_x: idex of tmg used
 * @sel: selection signal
 */
void dpu_hw_lpctrl_gpc_init(struct dpu_hw_blk *hw, u32 tmg_x, bool sel);

/**
 * dpu_hw_lpctrl_sram_ip_en - config sram lp ip en
 * @hw: the lpctrl hardware pointer
 * @value: value to enable sram_lpctrl
 */
void dpu_hw_lpctrl_sram_ip_en(struct dpu_hw_blk *hw, uint32_t value);

/**
 * dpu_hw_lpctrl_sram_lp_config - config sram lp
 * @hw: the lpctrl hardware pointer
 * @enable: true to enable sram_lpctrl, false to disable sram_lpctrl
 */
void dpu_hw_lpctrl_sram_lp_config(struct dpu_hw_blk *hw, bool enable);
void dpu_hw_lpctrl_tmgx_gpc_enable(struct dpu_hw_blk *hw, uint32_t TMG_TYPE);
void dpu_hw_lpctrl_gpc_sel_cfg(struct dpu_hw_blk *hw, bool sel, uint32_t TMG_TYPE);
void dpu_hw_lpctrl_gpc_sd_delay_cfg(struct dpu_hw_blk *hw);
#endif
