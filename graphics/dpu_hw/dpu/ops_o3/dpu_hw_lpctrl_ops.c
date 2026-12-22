// SPDX-License-Identifier: GPL-2.0-only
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

#include "dpu_lpctrl.h"
#include "dpu_hw_lpctrl_ops.h"
#include "dpu_hw_dvfs_ops.h"
#include "dpu_addr_map.h"
#include "dpu_obuf_reg.h"
#include "dpu_platform_reg_info.h"

#define DVFS_LPCTRL_DISABLE_TIMEOUT_US 500
#define DVFS_LPCTRL_CUR_PROFILE_POLLING_TIMEOUT_US 100

#define MAX_VOTE_RTBASE_TIME 3
#define VOTE_CHECK_TIME 3
#define VOTE_WAIT_TIME 3

#define MEM_ACK_DEBOUNCE_BYPASS 0
#define MEM_ACK_DEBOUNCE_OUT_TIME 15
#define MEM_ACK_DEBOUNCE_IN_TIME 15

#define DVFS_LPCTRL_MAX_OBUF_LVL 0xFFFFFFFF

static uint32_t g_obuf0_dvfs_lvl = 0;
static uint32_t g_obuf1_dvfs_lvl = 0;
static bool g_obuf0_saved = false;
static bool g_obuf1_saved = false;

#define DPU_DVFS_CFG                                          0x2064
#define IDLE_GEAR_CFG                                         0x206c
#define PROFILE_RPT                                           0x105c

void dpu_hw_lpctrl_dvfs_status_dump(struct dpu_hw_blk *hw)
{
	dpu_lpctrl_dpu_dvfs_status_t dvfs_status;

	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	dvfs_status.val = DPU_REG_READ(hw, DPU_LPCTRL_DPU_DVFS_STATUS);
	DPU_INFO("dpu_dvfs_status is 0x%x\n", dvfs_status.val);
	DPU_INFO("dpu_dvfs_dfs_timeout_flag is 0x%x\n", dvfs_status.reg.dpu_dvfs_dfs_timeout_flag);
	DPU_INFO("dpu_state is 0x%x\n", dvfs_status.reg.dpu_state);
	DPU_INFO("dpu_dvfs_state is 0x%x\n", dvfs_status.reg.dpu_dvfs_state);
	DPU_INFO("dpu_state_idle is 0x%x\n", dvfs_status.reg.dpu_state_idle);
	DPU_INFO("dpu_dvfs_state_idle is 0x%x\n", dvfs_status.reg.dpu_dvfs_state_idle);
}

void dpu_hw_lpctrl_dvfs_clr(struct dpu_hw_blk *hw)
{
	uint32_t value = 0;

	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	value = MERGE_MASK_BITS(value, 1,
			DPU_LPCTRL_DPU_DVFS_CLR_DVFS_CLEAR_SHIFT,
			DPU_LPCTRL_DPU_DVFS_CLR_DVFS_CLEAR_MASK);
	DPU_REG_WRITE(hw, DPU_LPCTRL_DPU_DVFS_CLR, value, DIRECT_WRITE);
}

/* TODO: add intr type input later */
void dpu_hw_lpctrl_dvfs_intr_clr(struct dpu_hw_blk *hw)
{
	uint32_t value = 0;

	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	value = MERGE_MASK_BITS(value, 0,
			DPU_LPCTRL_ONL0_DBG_INT_INT_RAW_DVFS_INT_RAW_SHIFT,
			DPU_LPCTRL_ONL0_DBG_INT_INT_RAW_DVFS_INT_RAW_MASK);
	DPU_REG_WRITE(hw, DPU_LPCTRL_ONL0_DBG_INT_INT_RAW, value, DIRECT_WRITE);
}

/* TODO: add intr type input later */
void dpu_hw_lpctrl_dvfs_intr_enable(struct dpu_hw_blk *hw)
{
	uint32_t value = 0;

	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	value = MERGE_MASK_BITS(value, 1,
			DPU_LPCTRL_ONL0_DBG_INT_INT_MASK_DVFS_INT_MASK_SHIFT,
			DPU_LPCTRL_ONL0_DBG_INT_INT_MASK_DVFS_INT_MASK_MASK);
	DPU_REG_WRITE(hw, DPU_LPCTRL_ONL0_DBG_INT_INT_MASK, value, DIRECT_WRITE);
}

/* TODO: add intr type input later */
void dpu_hw_lpctrl_dvfs_intr_disable(struct dpu_hw_blk *hw)
{
	uint32_t value = 0;

	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	value = MERGE_MASK_BITS(value, 0,
			DPU_LPCTRL_ONL0_DBG_INT_INT_MASK_DVFS_INT_MASK_SHIFT,
			DPU_LPCTRL_ONL0_DBG_INT_INT_MASK_DVFS_INT_MASK_MASK);
	DPU_REG_WRITE(hw, DPU_LPCTRL_ONL0_DBG_INT_INT_MASK, value, DIRECT_WRITE);
}

int dpu_hw_lpctrl_dvfs_enable(struct dpu_hw_blk *hw, uint8_t tmg_idx)
{
	uint32_t value = 0;

	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return -EINVAL;
	}

	if (tmg_idx == TMG_BLOCK_0) {
		value = MERGE_MASK_BITS(value, 1,
				DPU_LPCTRL_DPU_DVFS_CTRL_FRAME_IDLE0_DVFS_EN_SHIFT,
				DPU_LPCTRL_DPU_DVFS_CTRL_FRAME_IDLE0_DVFS_EN_MASK);
		value = MERGE_MASK_BITS(value, 1,
				DPU_LPCTRL_DPU_DVFS_CTRL_FRAME_ACTIVE0_DVFS_EN_SHIFT,
				DPU_LPCTRL_DPU_DVFS_CTRL_FRAME_ACTIVE0_DVFS_EN_MASK);
	} else if (tmg_idx == TMG_BLOCK_1) {
		value = MERGE_MASK_BITS(value, 1,
				DPU_LPCTRL_DPU_DVFS_CTRL_FRAME_IDLE1_DVFS_EN_SHIFT,
				DPU_LPCTRL_DPU_DVFS_CTRL_FRAME_IDLE1_DVFS_EN_MASK);
		value = MERGE_MASK_BITS(value, 1,
				DPU_LPCTRL_DPU_DVFS_CTRL_FRAME_ACTIVE1_DVFS_EN_SHIFT,
				DPU_LPCTRL_DPU_DVFS_CTRL_FRAME_ACTIVE1_DVFS_EN_MASK);
	} else {
		DPU_ERROR("the tmg can't be used\n");
		return -EINVAL;
	}

	if ((g_obuf0_dvfs_lvl != 0) && (g_obuf0_dvfs_lvl != DVFS_LPCTRL_MAX_OBUF_LVL))
		DPU_REG_WRITE_BARE(&g_dpu_hw,
				DPU_OBUF_OFFSET + DPU_OBUF_OBUF0_DPU_DVFS_LVL_CFG, g_obuf0_dvfs_lvl);
	g_obuf0_saved = false;
	if ((g_obuf1_dvfs_lvl != 0) && (g_obuf1_dvfs_lvl != DVFS_LPCTRL_MAX_OBUF_LVL))
		DPU_REG_WRITE_BARE(&g_dpu_hw,
				DPU_OBUF_OFFSET + DPU_OBUF_OBUF1_DPU_DVFS_LVL_CFG, g_obuf1_dvfs_lvl);
	g_obuf1_saved = false;

	value = MERGE_MASK_BITS(value, 1,
			DPU_LPCTRL_DPU_DVFS_CTRL_DPU_DVFS_EN_SHIFT,
			DPU_LPCTRL_DPU_DVFS_CTRL_DPU_DVFS_EN_MASK);
	DPU_REG_WRITE(hw, DPU_LPCTRL_DPU_DVFS_CTRL, value, DIRECT_WRITE);

	return 0;
}

int dpu_hw_lpctrl_dvfs_disable(struct dpu_hw_blk *hw)
{
	int timeout = DVFS_LPCTRL_CUR_PROFILE_POLLING_TIMEOUT_US;
	uint32_t cur_profile = 0;
	uint32_t base_profile = 0;
	uint32_t idle_profile = 0;
	uint32_t value = 0;

	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return -EINVAL;
	}

	// read base profile & idle profile
	value = DPU_REG_READ_BARE(&g_dpu_dvfs_hw, DPU_DVFS_CFG);
	base_profile = GET_BITS_VAL(value, 25, 4);
	value = DPU_REG_READ_BARE(&g_dpu_dvfs_hw, IDLE_GEAR_CFG);
	idle_profile = GET_BITS_VAL(value, 0, 4);

	// save current dvfs obuf level & set to MAX level
	if (!g_obuf0_saved) {
		g_obuf0_dvfs_lvl = DPU_REG_READ_BARE(&g_dpu_hw,
				DPU_OBUF_OFFSET + DPU_OBUF_OBUF0_DPU_DVFS_LVL_CFG);
		g_obuf0_saved = true;
	}
	if (g_obuf0_dvfs_lvl != DVFS_LPCTRL_MAX_OBUF_LVL)
		DPU_REG_WRITE_BARE(&g_dpu_hw,
				DPU_OBUF_OFFSET + DPU_OBUF_OBUF0_DPU_DVFS_LVL_CFG, DVFS_LPCTRL_MAX_OBUF_LVL);

	if (!g_obuf1_saved) {
		g_obuf1_dvfs_lvl = DPU_REG_READ_BARE(&g_dpu_hw,
				DPU_OBUF_OFFSET + DPU_OBUF_OBUF1_DPU_DVFS_LVL_CFG);
		g_obuf1_saved = true;
	}
	if (g_obuf1_dvfs_lvl != DVFS_LPCTRL_MAX_OBUF_LVL)
		DPU_REG_WRITE_BARE(&g_dpu_hw,
				DPU_OBUF_OFFSET + DPU_OBUF_OBUF1_DPU_DVFS_LVL_CFG, DVFS_LPCTRL_MAX_OBUF_LVL);

	// check current profile is base profile or idle profile
	do {
		value = DPU_REG_READ_BARE(&g_dpu_dvfs_hw, PROFILE_RPT);
		cur_profile = GET_BITS_VAL(value, 4, 4);

		if (cur_profile == base_profile || cur_profile == idle_profile)
			break;

		udelay(1);
		timeout--;
	} while (timeout > 0);

	if (timeout <= 0) {
		DPU_WARN("WARNING: dpu_dvfs polling current profile timeout, "
				"current profile=%u\n", cur_profile);
	}

	timeout = DVFS_LPCTRL_DISABLE_TIMEOUT_US;
	DPU_REG_WRITE(hw, DPU_LPCTRL_DPU_DVFS_CTRL, 0, DIRECT_WRITE);
	udelay(1);
	do {
		value = DPU_REG_READ(hw, DPU_LPCTRL_DPU_DVFS_STATUS);
		if (value & BIT(DPU_LPCTRL_DPU_DVFS_STATUS_DPU_DVFS_STATE_IDLE_SHIFT))
			break;
		udelay(1);
		timeout--;
	} while (timeout > 0);

	if (!timeout) {
		DPU_ERROR("fatal error: lpctrl dvfs disable timeout\n");
		dpu_hw_media1_dvfs_volt_dump(1);
		return -EINVAL;
	}

	dpu_hw_lpctrl_dvfs_clr(hw);

	return 0;
}

void dpu_hw_lpctrl_doze_cfg(struct dpu_hw_blk *hw, bool enable)
{
	uint32_t value = 0;
	uint32_t bit_val = enable ? 1 : 0;

	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	value = MERGE_MASK_BITS(value, bit_val,
			DPU_LPCTRL_DPU_DOZE_EN_DISP_SYSCTRL_DOZE_EN_SHIFT,
			DPU_LPCTRL_DPU_DOZE_EN_DISP_SYSCTRL_DOZE_EN_MASK);
	value = MERGE_MASK_BITS(value, bit_val,
			DPU_LPCTRL_DPU_DOZE_EN_DISP_PLL_DOZE_EN_SHIFT,
			DPU_LPCTRL_DPU_DOZE_EN_DISP_PLL_DOZE_EN_MASK);
	DPU_REG_WRITE(hw, DPU_LPCTRL_DPU_DOZE_EN, value, DIRECT_WRITE);
}

void dpu_hw_lpctrl_tmgx_gpc_enable(struct dpu_hw_blk *hw, uint32_t TMG_TYPE)
{
	uint32_t value = 0;

	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	if (TMG_TYPE == TMG_BLOCK_0) {
		value = MERGE_MASK_BITS(value, 1, DPU_LPCTRL_DPU_GPC_CTRL_TMG0_GPC_HW_EN_SHIFT,
			DPU_LPCTRL_DPU_GPC_CTRL_TMG0_GPC_HW_EN_MASK);
	} else if (TMG_TYPE == TMG_BLOCK_1) {
		value = MERGE_MASK_BITS(value, 1, DPU_LPCTRL_DPU_GPC_CTRL_TMG1_GPC_HW_EN_SHIFT,
			DPU_LPCTRL_DPU_GPC_CTRL_TMG1_GPC_HW_EN_MASK);
	} else {
		DPU_ERROR("the tmg can't be used\n");
		return;
	}
	DPU_REG_WRITE(hw, DPU_LPCTRL_DPU_GPC_CTRL, value, DIRECT_WRITE);
}

void dpu_hw_lpctrl_gpc_sel_cfg(struct dpu_hw_blk *hw, bool sel, uint32_t TMG_TYPE)
{
	uint32_t value = DPU_REG_READ(hw, DPU_LPCTRL_DPU_GPC_CTRL);
	uint32_t bit_val = sel ? 1 : 0;

	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	value = MERGE_MASK_BITS(value, bit_val,
		DPU_LPCTRL_DPU_GPC_CTRL_GPC_DPU_P1_PWRON_DONE_SEL_SHIFT,
		DPU_LPCTRL_DPU_GPC_CTRL_GPC_DPU_P1_PWRON_DONE_SEL_MASK);
	value = MERGE_MASK_BITS(value, bit_val,
		DPU_LPCTRL_DPU_GPC_CTRL_MEM_LP_RDY_SEL_SHIFT,
		DPU_LPCTRL_DPU_GPC_CTRL_MEM_LP_RDY_SEL_MASK);
	if (TMG_TYPE == TMG_BLOCK_0) {
		value = MERGE_MASK_BITS(value, bit_val,
			DPU_LPCTRL_DPU_GPC_CTRL_TMG0_PWRUP_RDY_SEL_SHIFT,
			DPU_LPCTRL_DPU_GPC_CTRL_TMG0_PWRUP_RDY_SEL_MASK);
	} else if (TMG_TYPE == TMG_BLOCK_1) {
		value = MERGE_MASK_BITS(value, bit_val,
			DPU_LPCTRL_DPU_GPC_CTRL_TMG1_PWRUP_RDY_SEL_SHIFT,
			DPU_LPCTRL_DPU_GPC_CTRL_TMG1_PWRUP_RDY_SEL_MASK);
	} else {
		DPU_ERROR("the tmg can't be used\n");
		return;
	}
	DPU_REG_WRITE(hw, DPU_LPCTRL_DPU_GPC_CTRL, value, DIRECT_WRITE);
}

void dpu_hw_lpctrl_gpc_sd_delay_cfg(struct dpu_hw_blk *hw)
{
	uint32_t value = 0;

	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	value = DPU_REG_READ(hw, DPU_LPCTRL_DPU_GPC_CTRL);
	value = MERGE_MASK_BITS(value, 0, DPU_LPCTRL_DPU_GPC_CTRL_PWRUP_SD_NUM_SHIFT,
		DPU_LPCTRL_DPU_GPC_CTRL_PWRUP_SD_NUM_MASK);
	DPU_REG_WRITE(hw, DPU_LPCTRL_DPU_GPC_CTRL, value, DIRECT_WRITE);
}

void dpu_hw_lpctrl_gpc_init(struct dpu_hw_blk *hw, uint32_t TMG_TYPE, bool sel)
{
	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	dpu_hw_lpctrl_tmgx_gpc_enable(hw, TMG_TYPE);
	dpu_hw_lpctrl_gpc_sel_cfg(hw, sel, TMG_TYPE);
	dpu_hw_lpctrl_gpc_sd_delay_cfg(hw);
}

void dpu_hw_lpctrl_sram_ip_en(struct dpu_hw_blk *hw, uint32_t value)
{
	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_LPCTRL_SRAM_LPCTRL_IP_EN, value, CMDLIST_WRITE);
}

static void dpu_p0_sram_lp_config(struct dpu_hw_blk *hw, bool enable)
{
	uint32_t value;
	uint32_t hw_lp_en;

	/*
	 * SRAM_LPCTRL_EN (RW):
	 *     0: disable（default）
	 *     1: enable
	 * [3:0]: dpu_p0_hw_lp_en
	 */
	if (enable)
		hw_lp_en = 0xF;
	else
		hw_lp_en = 0;

	value = DPU_REG_READ(hw, DPU_LPCTRL_SRAM_LPCTRL_EN);
	value = MERGE_MASK_BITS(value, hw_lp_en,
			DPU_LPCTRL_SRAM_LPCTRL_EN_DPU_P0_HW_LP_EN_SHIFT,
			DPU_LPCTRL_SRAM_LPCTRL_EN_DPU_P0_HW_LP_EN_MASK);
	DPU_REG_WRITE(hw, DPU_LPCTRL_SRAM_LPCTRL_EN, value, DIRECT_WRITE);
}

static void dpu_p1h0_sram_lp_config(struct dpu_hw_blk *hw, bool enable)
{
	uint32_t value;
	uint32_t hw_lp_en;

	/*
	 * SRAM_LPCTRL_EN (RW):
	 *     0: disable（default）
	 *     1: enable
	 * [9:4]: dpu_p1h0_hw_lp_en
	 */
	if (enable)
		hw_lp_en = 0x3F;
	else
		hw_lp_en = 0;

	value = DPU_REG_READ(hw, DPU_LPCTRL_SRAM_LPCTRL_EN);
	value = MERGE_MASK_BITS(value, hw_lp_en,
			DPU_LPCTRL_SRAM_LPCTRL_EN_DPU_P1H0_HW_LP_EN_SHIFT,
			DPU_LPCTRL_SRAM_LPCTRL_EN_DPU_P1H0_HW_LP_EN_MASK);
	DPU_REG_WRITE(hw, DPU_LPCTRL_SRAM_LPCTRL_EN, value, DIRECT_WRITE);
}

static void dpu_p1h1_sram_lp_config(struct dpu_hw_blk *hw, bool enable)
{
	uint32_t value;
	uint32_t hw_lp_en;

	/*
	 * SRAM_LPCTRL_EN (RW):
	 *     0: disable（default）
	 *     1: enable
	 * [15:10]: dpu_p1h1_hw_lp_en
	 */
	if (enable)
		hw_lp_en = 0x3F;
	else
		hw_lp_en = 0;

	value = DPU_REG_READ(hw, DPU_LPCTRL_SRAM_LPCTRL_EN);
	value = MERGE_MASK_BITS(value, hw_lp_en,
			DPU_LPCTRL_SRAM_LPCTRL_EN_DPU_P1H1_HW_LP_EN_SHIFT,
			DPU_LPCTRL_SRAM_LPCTRL_EN_DPU_P1H1_HW_LP_EN_MASK);
	DPU_REG_WRITE(hw, DPU_LPCTRL_SRAM_LPCTRL_EN, value, DIRECT_WRITE);
}

static void dpu_p2_sram_lp_config(struct dpu_hw_blk *hw, bool enable)
{
	uint32_t value;
	uint32_t hw_lp_en;

	/*
	 * SRAM_LPCTRL_EN (RW):
	 *     0: disable（default）
	 *     1: enable
	 * [16]: dpu_p2_hw_lp_en
	 */
	if (enable)
		hw_lp_en = 0x1;
	else
		hw_lp_en = 0;

	value = DPU_REG_READ(hw, DPU_LPCTRL_SRAM_LPCTRL_EN);
	value = MERGE_MASK_BITS(value, hw_lp_en,
			DPU_LPCTRL_SRAM_LPCTRL_EN_DPU_P2_HW_LP_EN_SHIFT,
			DPU_LPCTRL_SRAM_LPCTRL_EN_DPU_P2_HW_LP_EN_MASK);
	DPU_REG_WRITE(hw, DPU_LPCTRL_SRAM_LPCTRL_EN, value, DIRECT_WRITE);
}

static void dpu_p3_sram_lp_config(struct dpu_hw_blk *hw, bool enable)
{
	uint32_t value;
	uint32_t hw_lp_en;

	/*
	 * SRAM_LPCTRL_EN (RW):
	 *     0: disable（default）
	 *     1: enable
	 * [17]: dpu_p3_hw_lp_en
	 */
	if (enable)
		hw_lp_en = 0x1;
	else
		hw_lp_en = 0;

	value = DPU_REG_READ(hw, DPU_LPCTRL_SRAM_LPCTRL_EN);
	value = MERGE_MASK_BITS(value, hw_lp_en,
			DPU_LPCTRL_SRAM_LPCTRL_EN_DPU_P3_HW_LP_EN_SHIFT,
			DPU_LPCTRL_SRAM_LPCTRL_EN_DPU_P3_HW_LP_EN_MASK);
	DPU_REG_WRITE(hw, DPU_LPCTRL_SRAM_LPCTRL_EN, value, DIRECT_WRITE);
}

void dpu_hw_lpctrl_sram_lp_config(struct dpu_hw_blk *hw, bool enable)
{
	dpu_p0_sram_lp_config(hw, enable);
	dpu_p1h0_sram_lp_config(hw, enable);
	dpu_p1h1_sram_lp_config(hw, enable);
	dpu_p2_sram_lp_config(hw, enable);
	dpu_p3_sram_lp_config(hw, enable);
	DPU_REG_WRITE(hw, DPU_LPCTRL_SRAM_LPCTRL_IP_EN, 0x3ffff, DIRECT_WRITE);
}
