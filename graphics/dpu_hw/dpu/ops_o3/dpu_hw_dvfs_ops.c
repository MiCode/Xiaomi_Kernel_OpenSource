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

#include "dpu_hw_dvfs_ops.h"
#include "dpu_platform_reg_info.h"
#include "dpu_addr_map.h"

/* lpis actrl*/
#define DPU_HW_DVFS_AVS_VOLT_DELTA_0                              0x1fd4
#define DPU_HW_DVFS_AVS_VOLT_DELTA_1                              0x1ff4

#define DPU_AVS_VOLT_MIN 350
#define DPU_AVS_VOLT_MAX 800

/* media1_ctrl */
#define DPU_DVFS_CHIP_PAD_SEL                                 0x3000

/* media1_crg */
#define MEDIA1_CRG_RST0                                       0x0880
#define MEDIA1_CRG_CLKGT2_SET                                 0x0840
#define MEDIA1_CRG_CLKGT2_CLR                                 0x0844

/* dpu_dvfs_reg */
#define DPU_DVFS_CFG                                          0x2064
#define IDLE_GEAR_CFG                                         0x206c
#define DPU_DVFS_BYPASS                                       0x2068
#define VOLT_SCALE_RATE                                       0x2050
#define VOLT_PRE_TIME                                         0x2054
#define VOLT_FIX_TIME                                         0x2058
#define VOLT_ACK_TIMEOUT                                      0x204c
#define FREQ_TIME_CFG                                         0x2060
#define DVFS_PROFILE_0                                        0x2000
#define DVFS_PROFILE_1                                        0x2004
#define DVFS_PROFILE_2                                        0x2008
#define DVFS_PROFILE_3                                        0x200c
#define DVFS_PROFILE_4                                        0x2010
#define DVFS_PROFILE_5                                        0x2014
#define DVFS_PROFILE_6                                        0x2018
#define DVFS_PROFILE_7                                        0x201c
#define DVFS_PROFILE_8                                        0x2020
#define DVFS_PROFILE_9                                        0x2024
#define SOFT_CONTTRL_VOLT                                     0x2028
#define DVS_FSM_RPT                                           0x102c
#define DFS_FSM_RPT0                                          0x1030
#define DFS_FSM_RPT1                                          0x1034
#define DPU_DVFS_IDLE                                         0x1038
#define INTF_INPUT_RPT                                        0x103c
#define INTF_OUTPUT_PLLEN_RPT                                 0x1040
#define INTF_OUTPUT_TODPU_RPT                                 0x1044
#define INTF_OUTPUT_CLK0_RPT                                  0x1048
#define INTF_OUTPUT_CLK1_RPT                                  0x104c
#define INTF_OUTPUT_CLK2_RPT                                  0x1050
#define INTF_OUTPUT_VOLT_RPT                                  0x1054
#define INTF_OUTPUT_MEMVVOLT_RPT                              0x1058
#define PROFILE_RPT                                           0x105c
#define SOFT_CONTTRL_PLL                                      0x202c
#define SOFT_CONTTRL_FREQ0_0                                  0x2030
#define SOFT_CONTTRL_FREQ0_1                                  0x2034
#define SOFT_CONTTRL_FREQ1_0                                  0x2038
#define SOFT_CONTTRL_FREQ1_1                                  0x203c
#define SOFT_CONTTRL_FREQ2_0                                  0x2040
#define SOFT_CONTTRL_FREQ2_1                                  0x2044
#define INIT_PROFILE                                          0x2048
#define HW_VOTE_EN                                            0x1000
#define SOFT_VOTE_PROFILE                                     0x1004
#define INTR_DPU_DVFS_TIMEOUT_MASK_RAW                        0x1008
#define INTR_DPU_DVFS_TIMEOUT_MASK_MASK                       0x1010
#define INTR_DPU_DVFS_TIMEOUT_MASK_STATUS                     0x1014
#define INTR_DPU_DVFS_DONE_MASK                               0x1018
#define DVFS_FSM_RPT                                          0x1028

/* dpu_lpctrl */
#define DPU_DVFS_CTRL                                         0x0040
#define DPU_DVFS_TIMER                                        0x0044
#define DPU_DVFS_STATUS                                       0x0048

/* peri_crg */
#define INTR_STATUS_PLL                                       0x0398
#define PPLL0_VOTE_MASK                                       0x040c
#define CLKST14                                               0x19ec
#define RST8                                                  0x30b0
#define GPLL_VOTE_CFG                                         0x3300
#define GPLL_DEBUG_STATE                                      0x332c
#define PPLL0_VOTE_CFG                                        0x3330
#define PPLL0_DEBUG_STATE                                     0x335c
#define PERI_CRG_STATUS0                                      0x0038
#define PERI_CRG_STATUS1                                      0x003c

/* media1_ctrl */
#define MEDIA1_CTRL_DUMP_STATUS                               0x11c8

#define DPU_055_VOLTAGE_CODE (0x38)
#define DPU_060_VOLTAGE_CODE (0x42)
#define DPU_065_VOLTAGE_CODE (0x4c)
#define DPU_070_VOLTAGE_CODE (0x56)
#define DPU_075_VOLTAGE_CODE (0x60)
#define DPU_080_VOLTAGE_CODE (0x6a)
#define DPU_POWER_OFF_VOLTAGE_CODE (0x00)

#define DVFS_VOLT_CFG_TIMEOUT_US 200
#define DVFS_FREQ_CFG_TIMEOUT_US 42
#define DVFS_HW_VOLT_TIMEOUT_US 500
#define DVFS_SW_VOLT_TIMEOUT_US 1000
#define DVFS_LPCTRL_DISABLE_TIMEOUT_US 150

#define DPU_FIELD_MASK(width)  ((1U << (width)) - 1U)
#define DPU_GET_FIELD(val, lsb, width) (((val) >> (lsb)) & DPU_FIELD_MASK(width))
#define DPU_GET6(val, lsb)  DPU_GET_FIELD((val), (lsb), 6)
#define DPU_JOIN_BITS(low, low_w, high) (((low) & DPU_FIELD_MASK(low_w)) | ((high) << (low_w)))

/* AVS sign bit mask (bit 5 of 6-bit field) */
#define DPU_AVS_SIGN_BIT    BIT(5)
#define DPU_AVS_VALUE_MASK  0x1F

/* Extract AVS value (delta magnitude, bits[4:0]) */
#define DPU_AVS_VAL(raw)    ((raw) & DPU_AVS_VALUE_MASK)
/* Extract AVS sign (bit 5): 0 = voltage decrease, 1 = voltage increase */
#define DPU_AVS_SIGN(raw)   ((raw) & DPU_AVS_SIGN_BIT)

#define DPU_AVS_055(val) DPU_GET6((val), 0)
#define DPU_AVS_060(val) DPU_GET6((val), 6)
#define DPU_AVS_065(val0, val1) \
	(DPU_GET_FIELD((val0), 12, 4) | (DPU_GET_FIELD((val1), 0, 2) << 4))
#define DPU_AVS_075(val) DPU_GET6((val), 2)
#define DPU_AVS_080(val) DPU_GET6((val), 8)

#define VOLT_CODE_TO_VOLT_STEP       5
#define BSAE_VOLT_VAL	             270

typedef union {
	uint32_t reg_value;
	struct {
		uint32_t clk_core_sw         :1; // 0: GPLL 1: PPLLX
		uint32_t clk_core_div        :6;
		uint32_t clk_noc_data_sw     :1; // 0: GPLL 1: PPLLX
		uint32_t clk_noc_data_div    :6;
		uint32_t clk_noc_cfg_sw      :1; // 0: GPLL 1: PPLLX
		uint32_t clk_noc_cfg_div     :6;
		uint32_t volt_code           :8;
		uint32_t reserved            :3;
	} bits;
} profile_table_reg;


static bool g_dpu_dvfs_initialized = false;
static bool g_lock_volt = false;

void dpu_hw_dvfs_set_lock_volt(bool lock)
{
	g_lock_volt = lock;
	DPU_INFO("lock_volt set to %d\n", lock);
}

static profile_table_reg g_profile_table[DVFS_PROFILE_MAX_NUM] = {
	[DVFS_PROFILE_055_LOW] = {
		.bits.volt_code = DPU_055_VOLTAGE_CODE,
		.bits.clk_noc_data_sw = 0,
		.bits.clk_noc_data_div = 47,
		.bits.clk_noc_cfg_sw = 0,
		.bits.clk_noc_cfg_div = 61,
		.bits.clk_core_sw = 0,
		.bits.clk_core_div = 59,
	},
	[DVFS_PROFILE_055_MID] = {
		.bits.volt_code = DPU_055_VOLTAGE_CODE,
		.bits.clk_noc_data_sw = 0,
		.bits.clk_noc_data_div = 7,
		.bits.clk_noc_cfg_sw = 0,
		.bits.clk_noc_cfg_div = 27,
		.bits.clk_core_sw = 0,
		.bits.clk_core_div = 9,
	},
	[DVFS_PROFILE_055] = {
		.bits.volt_code = DPU_055_VOLTAGE_CODE,
		.bits.clk_noc_data_sw = 0,
		.bits.clk_noc_data_div = 7,
		.bits.clk_noc_cfg_sw = 0,
		.bits.clk_noc_cfg_div = 18,
		.bits.clk_core_sw = 0,
		.bits.clk_core_div = 8,
	},
	[DVFS_PROFILE_060_LOW] = {
		.bits.volt_code = DPU_060_VOLTAGE_CODE,
		.bits.clk_noc_data_sw = 0,
		.bits.clk_noc_data_div = 7,
		.bits.clk_noc_cfg_sw = 0,
		.bits.clk_noc_cfg_div = 18,
		.bits.clk_core_sw = 0,
		.bits.clk_core_div = 8,
	},
	[DVFS_PROFILE_060] = {
		.bits.volt_code = DPU_060_VOLTAGE_CODE,
		.bits.clk_noc_data_sw = 0,
		.bits.clk_noc_data_div = 3,
		.bits.clk_noc_cfg_sw = 0,
		.bits.clk_noc_cfg_div = 13,
		.bits.clk_core_sw = 0,
		.bits.clk_core_div = 4,
	},
	[DVFS_PROFILE_065] = {
		.bits.volt_code = DPU_065_VOLTAGE_CODE,
		.bits.clk_noc_data_sw = 0,
		.bits.clk_noc_data_div = 2,
		.bits.clk_noc_cfg_sw = 0,
		.bits.clk_noc_cfg_div = 8,
		.bits.clk_core_sw = 0,
		.bits.clk_core_div = 3,
	},
	[DVFS_PROFILE_075] = {
		.bits.volt_code = DPU_075_VOLTAGE_CODE,
		.bits.clk_noc_data_sw = 1,
		.bits.clk_noc_data_div = 1,
		.bits.clk_noc_cfg_sw = 0,
		.bits.clk_noc_cfg_div = 6,
		.bits.clk_core_sw = 0,
		.bits.clk_core_div = 2,
	},
	[DVFS_PROFILE_080] = {
		.bits.volt_code = DPU_080_VOLTAGE_CODE,
		.bits.clk_noc_data_sw = 0,
		.bits.clk_noc_data_div = 1,
		.bits.clk_noc_cfg_sw = 0,
		.bits.clk_noc_cfg_div = 6,
		.bits.clk_core_sw = 1,
		.bits.clk_core_div = 1,
	},
	[DVFS_PROFILE_080_LOW_TEMP] = {
		.bits.volt_code = DPU_080_VOLTAGE_CODE,
		.bits.clk_noc_data_sw = 1,
		.bits.clk_noc_data_div = 1,
		.bits.clk_noc_cfg_sw = 0,
		.bits.clk_noc_cfg_div = 6,
		.bits.clk_core_sw = 0,
		.bits.clk_core_div = 2,
	},
};

static uint32_t g_profile_volt_val_table[DVFS_PROFILE_MAX_NUM] = {
	[DVFS_PROFILE_055_LOW]     = 550,
	[DVFS_PROFILE_055_MID]     = 550,
	[DVFS_PROFILE_055]         = 550,
	[DVFS_PROFILE_060_LOW]     = 600,
	[DVFS_PROFILE_060]         = 600,
	[DVFS_PROFILE_065]         = 650,
	[DVFS_PROFILE_075]         = 750,
	[DVFS_PROFILE_080]         = 800,
	[DVFS_PROFILE_080_LOW_TEMP] = 800,
};

void dpu_hw_media1_dvfs_avs_val_get(struct avs_val_info *avs_val_info)
{
	avs_val_info->avs_actrl0_val = DPU_REG_READ_BARE(&g_lpis_actrl_hw, DPU_HW_DVFS_AVS_VOLT_DELTA_0);
	avs_val_info->avs_actrl1_val = DPU_REG_READ_BARE(&g_lpis_actrl_hw, DPU_HW_DVFS_AVS_VOLT_DELTA_1);
}

void dpu_hw_media1_dvfs_get_volt_info(uint32_t profile, uint32_t *volt_val, uint32_t *reg_val)
{
	if (!volt_val || !reg_val) {
		DPU_ERROR("%pK %pK\n",volt_val, reg_val);
		return;
	}

	if (profile >= DVFS_PROFILE_MAX_NUM) {
		DPU_ERROR("profile %d is invalid\n", profile);
		return;
	}

	*reg_val = g_profile_table[profile].bits.volt_code;
	*volt_val = g_profile_table[profile].bits.volt_code * VOLT_CODE_TO_VOLT_STEP + BSAE_VOLT_VAL;
}


static bool is_gpll_sel(uint32_t profile)
{
	if ((g_profile_table[profile].bits.clk_core_sw == 0) ||
		(g_profile_table[profile].bits.clk_noc_data_sw == 0) ||
		(g_profile_table[profile].bits.clk_noc_cfg_sw == 0))
		return true;

	return false;
}

static bool is_ppllx_sel(uint32_t profile)
{
	if ((g_profile_table[profile].bits.clk_core_sw == 1) ||
		(g_profile_table[profile].bits.clk_noc_data_sw == 1) ||
		(g_profile_table[profile].bits.clk_noc_cfg_sw == 1))
		return true;

	return false;
}

static void media1_dvfs_clk_open(void)
{
	/* media1_crg RST0 */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, MEDIA1_CRG_RST0, BIT(28));
	/* media1_crg CLKGT2 open */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, MEDIA1_CRG_CLKGT2_SET, BIT(7));
}

static void media1_dvfs_clk_close(void)
{
	/* media1_crg CLKGT2 close */
	DPU_REG_WRITE_BARE(&g_media1_crg_hw, MEDIA1_CRG_CLKGT2_CLR, BIT(7));
}

static void media1_dvfs_idle_gear_cfg(uint32_t profile)
{
	uint32_t value = 0;

	value = DPU_REG_READ_BARE(&g_dpu_dvfs_hw, IDLE_GEAR_CFG);
	value = MERGE_BITS(value, profile, 0, 4); // idle_profile
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, IDLE_GEAR_CFG, value);
}

static void media1_dvfs_base_cfg(uint32_t base_profile)
{
	uint32_t value = 0;

	value = DPU_REG_READ_BARE(&g_dpu_dvfs_hw, DPU_DVFS_CFG);
	value = MERGE_BITS(value, 0, 29, 1); // dvs_mode, 0: SPMI 1: DVS
	value = MERGE_BITS(value, base_profile, 25, 4); // base_profile
	value = MERGE_BITS(value, DVFS_PROFILE_MAX_NUM, 21, 4); // max_pofile
	value = MERGE_BITS(value, 0, 19, 1); // dvs_wait_mode
	value = MERGE_BITS(value, 0, 18, 1); // dvs_done_ack_sel, 0: pre_ack 1: post_ack
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, DPU_DVFS_CFG, value);

	value = DPU_REG_READ_BARE(&g_dpu_dvfs_hw, IDLE_GEAR_CFG);
	value = MERGE_BITS(value, DVFS_PROFILE_055, 0, 4); // idle_profile
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, IDLE_GEAR_CFG, value);
}

static void media1_dvfs_bypass(bool enable)
{
	uint32_t value;

	value = DPU_REG_READ_BARE(&g_dpu_dvfs_hw, DPU_DVFS_BYPASS);
	/*
	 * DPU_DVFS_BYPASS:
	 * [0]: bypass_auto_gate
	 *     0: unbypass auto cg
	 *     1: bypass auto cg (default)
	 */
	value = MERGE_BITS(value, enable ? 1 : 0, 0, 1);
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, DPU_DVFS_BYPASS, value);
}

static void media1_dvfs_volt_freq_init(void)
{
	uint32_t value = 0;

	value = DPU_REG_READ_BARE(&g_dpu_dvfs_hw, VOLT_SCALE_RATE);
	value = MERGE_BITS(value, 139, 14, 14); // volt_rate_dn_cfg
	value = MERGE_BITS(value,  45,  0, 14); // volt_rate_up_cfg
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, VOLT_SCALE_RATE, value);

	value = DPU_REG_READ_BARE(&g_dpu_dvfs_hw, VOLT_PRE_TIME);
	value = MERGE_BITS(value, 15, 10, 10); // volt_dn_pre_time
	value = MERGE_BITS(value, 12,  0, 10); // volt_up_pre_time
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, VOLT_PRE_TIME, value);

	value = DPU_REG_READ_BARE(&g_dpu_dvfs_hw, VOLT_FIX_TIME);
	value = MERGE_BITS(value, 25, 10, 10); // volt_dn_fix_time
	value = MERGE_BITS(value, 50,  0, 10); // volt_up_fix_time
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, VOLT_FIX_TIME, value);

	value = DPU_REG_READ_BARE(&g_dpu_dvfs_hw, VOLT_ACK_TIMEOUT);
	value = MERGE_BITS(value, 1000, 16, 16); // volt_ack_timeout for post_ack
	value = MERGE_BITS(value,  300,  0, 16); // volt_ack_timeout for pre_ack
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, VOLT_ACK_TIMEOUT, value);

	value = DPU_REG_READ_BARE(&g_dpu_dvfs_hw, FREQ_TIME_CFG);
	value = MERGE_BITS(value, 210, 16, 8); // pll timeout threshold
	value = MERGE_BITS(value, 255,  8, 8); // gate cfg delay
	value = MERGE_BITS(value, 255,  0, 8); // div cfg dalay
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, FREQ_TIME_CFG, value);
}

static void media1_dvfs_profile_table_init(void)
{
	/* PROFILE0 */
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, DVFS_PROFILE_0,
			g_profile_table[DVFS_PROFILE_055_LOW].reg_value);

	/* PROFILE1 */
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, DVFS_PROFILE_1,
			g_profile_table[DVFS_PROFILE_055_MID].reg_value);

	/* PROFILE2 */
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, DVFS_PROFILE_2,
			g_profile_table[DVFS_PROFILE_055].reg_value);

	/* PROFILE3 */
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, DVFS_PROFILE_3,
			g_profile_table[DVFS_PROFILE_060_LOW].reg_value);

	/* PROFILE4 */
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, DVFS_PROFILE_4,
			g_profile_table[DVFS_PROFILE_060].reg_value);

	/* PROFILE5 */
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, DVFS_PROFILE_5,
			g_profile_table[DVFS_PROFILE_065].reg_value);

	/* PROFILE6 */
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, DVFS_PROFILE_6,
			g_profile_table[DVFS_PROFILE_075].reg_value);

	/* PROFILE7 */
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, DVFS_PROFILE_7,
			g_profile_table[DVFS_PROFILE_080].reg_value);

	/* PROFILE8 */
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, DVFS_PROFILE_8,
			g_profile_table[DVFS_PROFILE_080_LOW_TEMP].reg_value);
}

void dpu_hw_media1_dvfs_profile_table_update(struct dpu_update_profile_table_info *update_profile_table_info)
{
	uint32_t avs_val[DVFS_PROFILE_MAX_NUM];
	uint32_t volt_val;
	uint32_t avs_actrl0_val;
	uint32_t avs_actrl1_val;
	uint8_t delta;
	int32_t delta_mv;
	int i;

	if (update_profile_table_info->update_mode_sel == DPU_PROFILE_TABLE_UPDATE_BY_VOLT) {
		DPU_INFO("update dvfs profile VOLT_OFFSET = %d\n",
			update_profile_table_info->volt_offset);

		for (i = DVFS_PROFILE_055_LOW; i < DVFS_PROFILE_MAX_NUM; i++) {
			volt_val = g_profile_volt_val_table[i] + update_profile_table_info->volt_offset;
			g_profile_table[i].bits.volt_code = (volt_val - BSAE_VOLT_VAL) / VOLT_CODE_TO_VOLT_STEP;
			DPU_INFO("update dvfs profile %d = %d, volt =  mV%d\n", i, g_profile_table[i].bits.volt_code, volt_val);
		}
	} else if (update_profile_table_info->update_mode_sel == DPU_PROFILE_TABLE_UPDATE_BY_AVS
			|| (update_profile_table_info->update_mode_sel ==
		DPU_PROFILE_TABLE_UPDATE_BY_AVS_INIT)) {
		if (g_lock_volt) {
			DPU_INFO("profile table locked, skip AVS update\n");
			return;
		}
		avs_actrl0_val = update_profile_table_info->avs_val_info.avs_actrl0_val;
		avs_actrl1_val = update_profile_table_info->avs_val_info.avs_actrl1_val;
		avs_val[DVFS_PROFILE_055_LOW] = DPU_AVS_055(avs_actrl0_val);
		avs_val[DVFS_PROFILE_055_MID] = DPU_AVS_055(avs_actrl0_val);
		avs_val[DVFS_PROFILE_055] = DPU_AVS_055(avs_actrl0_val);
		avs_val[DVFS_PROFILE_060_LOW] = DPU_AVS_060(avs_actrl0_val);
		avs_val[DVFS_PROFILE_060] = DPU_AVS_060(avs_actrl0_val);
		avs_val[DVFS_PROFILE_065] = DPU_AVS_065(avs_actrl0_val, avs_actrl1_val);
		avs_val[DVFS_PROFILE_075] = DPU_AVS_075(avs_actrl1_val);
		avs_val[DVFS_PROFILE_080] = DPU_AVS_080(avs_actrl1_val);
		avs_val[DVFS_PROFILE_080_LOW_TEMP] = DPU_AVS_080(avs_actrl1_val);
		for (i = DVFS_PROFILE_055_LOW; i < DVFS_PROFILE_MAX_NUM; i++) {
			delta = DPU_AVS_VAL(avs_val[i]);
			delta_mv = delta * VOLT_CODE_TO_VOLT_STEP;

			if (DPU_AVS_SIGN(avs_val[i]))
				volt_val = g_profile_volt_val_table[i] + delta_mv;
			else
				volt_val = g_profile_volt_val_table[i] - delta_mv;

			g_profile_table[i].bits.volt_code = (volt_val - BSAE_VOLT_VAL) / VOLT_CODE_TO_VOLT_STEP;
			if (update_profile_table_info->update_mode_sel == DPU_PROFILE_TABLE_UPDATE_BY_AVS)
				DPU_DEBUG("update volt = %dmV, volt_reg_val = %u\n", volt_val, g_profile_table[i].bits.volt_code);
		}
	} else if (update_profile_table_info->update_mode_sel == DPU_PROFILE_TABLE_UPDATE_BY_VOLT_REG_VAL) {
		g_profile_table[update_profile_table_info->profile_id].bits.volt_code = update_profile_table_info->volt_reg_val;
		DPU_INFO("update profile = %d, volt_reg_val = %d\n",
			update_profile_table_info->profile_id, update_profile_table_info->volt_reg_val);
	}

	if (update_profile_table_info->update_mode_sel == DPU_PROFILE_TABLE_UPDATE_BY_AVS_INIT)
		return;

	media1_dvfs_profile_table_init();
}

void dpu_hw_media1_dvfs_profile_table_show(void)
{
	int i;
	uint32_t volt_val;

	for (i = DVFS_PROFILE_055_LOW; i < DVFS_PROFILE_MAX_NUM; i++) {
		volt_val = g_profile_table[i].bits.volt_code * VOLT_CODE_TO_VOLT_STEP + BSAE_VOLT_VAL;
		DPU_INFO("update volt = %dmV, volt_reg_val = %u\n", volt_val, g_profile_table[i].bits.volt_code);
	}
}

static void media1_dvfs_volt_cfg(int volt_code)
{
	uint32_t value;
	int timeout = DVFS_VOLT_CFG_TIMEOUT_US;

	/* step1 */
	/* set volt_data */
	value = 0;
	value = MERGE_BITS(value, volt_code, 2, 8);
	value |= 0xff << (2 + 16);
	/* set volt_valid to 1 */
	value = MERGE_BITS(value, 1, 1, 1);
	value |= 0x1 << (1 + 16);
	/* enable apb_wr_volt interface */
	value = MERGE_BITS(value, 1, 0, 1);
	value |= 0x1 << (0 + 16);
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_VOLT, value);

	DPU_UDELAY(50);

	/* step2
	 * wait for volt pre_ack
	 */
	do {
		value = DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTF_INPUT_RPT);
		if (value & BIT(5))
			break;
		DPU_UDELAY(1);
		timeout--;
	} while (timeout > 0);

	if (timeout) {
		DPU_DEBUG("success to init volt\n");
	} else {
		DPU_ERROR("fatal error: failed to init volt\n");
	}

	if (volt_code == DPU_POWER_OFF_VOLTAGE_CODE)
		DPU_UDELAY(3000);
	else
		DPU_UDELAY(300);

	/* step3
	 * set volt_valid to 0
	 */
	value = 0;
	value = MERGE_BITS(value, 0, 1, 1);
	value |= 0x1 << (1 + 16);
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_VOLT, value);

	/* step4
	 * disable apb_wr_volt interface
	 */
	value = 0;
	value = MERGE_BITS(value, 0, 0, 1);
	value |= 0x1 << (0 + 16);
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_VOLT, value);
}

static void media1_dvfs_pll_close(void)
{
	uint32_t value;

	/* close pll and enable apb_wr_pll interface */
	value = 1;
	value |= 0x7 << 16;
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_PLL, value);

	/* close clk_dpu_core clock */
	value = 0;
	value |= 0xC << 16;
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ0_0, value);

	/* close clk_dpu_noc_data clock */
	value = 0;
	value |= 0xC << 16;
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ1_0, value);

	/* close clk_dpu_noc_cfg clock */
	value = 0;
	value |= 0xC << 16;
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ2_0, value);

	/* disable apb_wr_pll interface */
	value = 1 << 16;
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ0_0, value);
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ1_0, value);
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ2_0, value);
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_PLL, value);
}

static void media1_dvfs_dump_intf_status(const char *stage);

static void media1_dvfs_check_div_done(const char *stage)
{
	uint32_t val;

	val = DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTF_INPUT_RPT);
	if (((val >> 16) & 0x3F) != 0x3f) {
		DPU_WARN("%s INTF_INPUT_RPT div_done[21:16]=0x%02x expected 0x3f val=0x%08x\n",
			  stage, (val >> 16) & 0x3F, val);
		media1_dvfs_dump_intf_status(stage);
	}
}

static void media1_dvfs_dump_intf_status(const char *stage)
{
	DPU_WARN("%s media1_ctrl 0x11c8=0x%08x peri_crg 0x38=0x%08x 0x3c=0x%08x\n",
		 stage,
		 DPU_REG_READ_BARE(&g_media1_ctrl_hw, MEDIA1_CTRL_DUMP_STATUS),
		 DPU_REG_READ_BARE(&g_peri_crg_hw, PERI_CRG_STATUS0),
		 DPU_REG_READ_BARE(&g_peri_crg_hw, PERI_CRG_STATUS1));

	DPU_WARN("%s 0x1028-0x105c: %08x %08x %08x %08x %08x %08x %08x %08x %08x %08x %08x %08x %08x %08x\n",
		 stage,
		 DPU_REG_READ_BARE(&g_dpu_dvfs_hw, DVFS_FSM_RPT),
		 DPU_REG_READ_BARE(&g_dpu_dvfs_hw, DVS_FSM_RPT),
		 DPU_REG_READ_BARE(&g_dpu_dvfs_hw, DFS_FSM_RPT0),
		 DPU_REG_READ_BARE(&g_dpu_dvfs_hw, DFS_FSM_RPT1),
		 DPU_REG_READ_BARE(&g_dpu_dvfs_hw, DPU_DVFS_IDLE),
		 DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTF_INPUT_RPT),
		 DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTF_OUTPUT_PLLEN_RPT),
		 DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTF_OUTPUT_TODPU_RPT),
		 DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTF_OUTPUT_CLK0_RPT),
		 DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTF_OUTPUT_CLK1_RPT),
		 DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTF_OUTPUT_CLK2_RPT),
		 DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTF_OUTPUT_VOLT_RPT),
		 DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTF_OUTPUT_MEMVVOLT_RPT),
		 DPU_REG_READ_BARE(&g_dpu_dvfs_hw, PROFILE_RPT));

	DPU_WARN("%s re-read 0x103c=0x%08x\n", stage,
		 DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTF_INPUT_RPT));
}

/* check golden value: [21:16]==0x3f, [9:8]==0x1, [11:10]==0x1, [13:12]==0x1 */
static void media1_dvfs_check_intf_input_rpt(const char *stage)
{
	uint32_t val;
	bool fail = false;

	val = DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTF_INPUT_RPT);
	if (((val >> 16) & 0x3F) != 0x3f) {
		DPU_WARN("%s INTF_INPUT_RPT div_done[21:16]=0x%02x expected 0x3f\n",
			  stage, (val >> 16) & 0x3F);
		fail = true;
	}
	if (((val >> 8) & 0x3) != 0x1) {
		DPU_WARN("%s INTF_INPUT_RPT clk_noc_cfg_sw[9:8]=0x%x expected 0x1\n",
			  stage, (val >> 8) & 0x3);
		fail = true;
	}
	if (((val >> 10) & 0x3) != 0x1) {
		DPU_WARN("%s INTF_INPUT_RPT clk_noc_data_sw[11:10]=0x%x expected 0x1\n",
			  stage, (val >> 10) & 0x3);
		fail = true;
	}
	if (((val >> 12) & 0x3) != 0x1) {
		DPU_WARN("%s INTF_INPUT_RPT clk_core_sw[13:12]=0x%x expected 0x1\n",
			  stage, (val >> 12) & 0x3);
		fail = true;
	}

	if (fail)
		media1_dvfs_dump_intf_status(stage);
}

/*
 * Check with sw-aware expected values:
 * sw=1 -> div_done 0x3f, sw fields 0x2 (PLL selected); sw=0 -> sw fields 0x1
 */
static void media1_dvfs_check_intf_input_rpt_sw(const char *stage, int profile)
{
	uint32_t val;
	uint32_t exp_cfg, exp_data, exp_core;
	bool fail = false;

	exp_cfg  = g_profile_table[profile].bits.clk_noc_cfg_sw  ? 0x2 : 0x1;
	exp_data = g_profile_table[profile].bits.clk_noc_data_sw ? 0x2 : 0x1;
	exp_core = g_profile_table[profile].bits.clk_core_sw     ? 0x2 : 0x1;

	val = DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTF_INPUT_RPT);
	if (((val >> 16) & 0x3F) != 0x3f) {
		DPU_WARN("%s INTF_INPUT_RPT div_done[21:16]=0x%02x expected 0x3f\n",
			  stage, (val >> 16) & 0x3F);
		fail = true;
	}
	if (((val >> 8) & 0x3) != exp_cfg) {
		DPU_WARN("%s INTF_INPUT_RPT clk_noc_cfg_sw[9:8]=0x%x expected 0x%x\n",
			  stage, (val >> 8) & 0x3, exp_cfg);
		fail = true;
	}
	if (((val >> 10) & 0x3) != exp_data) {
		DPU_WARN("%s INTF_INPUT_RPT clk_noc_data_sw[11:10]=0x%x expected 0x%x\n",
			  stage, (val >> 10) & 0x3, exp_data);
		fail = true;
	}
	if (((val >> 12) & 0x3) != exp_core) {
		DPU_WARN("%s INTF_INPUT_RPT clk_core_sw[13:12]=0x%x expected 0x%x\n",
			  stage, (val >> 12) & 0x3, exp_core);
		fail = true;
	}

	if (fail)
		media1_dvfs_dump_intf_status(stage);
}
static void media1_dvfs_freq_cfg(int profile)
{
	uint32_t value;
	uint32_t core_gpll_div;
	int timeout = DVFS_FREQ_CFG_TIMEOUT_US;

	/* step1 */
	/* set pll_en to 1 & enable apb_wr_pll interface */
	value = 0x7;
	value |=  0x7 << 16;
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_PLL, value);

	DPU_UDELAY(10);

	/* step2 */
	/* wait for pll lock done */
	do {
		value = DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTF_INPUT_RPT);
		if ((value & BIT(7)) && (value & BIT(6)))
			break;
		timeout--;
		DPU_UDELAY(1);
	} while (timeout > 0);

	if (timeout)
		DPU_DEBUG("success to lock pll\n");
	else {
		DPU_ERROR("fatal error: failed to lock pll, value(INTF_INPUT_RPT): 0x%x\n", value);
		return;
	}

	/* open clk_dpu_core clock */
	value = 0;
	value |= 0xD | 0xD << 16;
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ0_0, value);

	/* open clk_dpu_noc_data clock */
	value = 0;
	value |= 0xD | 0xD << 16;
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ1_0, value);

	/* open clk_dpu_noc_cfg clock */
	value = 0;
	value |= 0xD | 0xD << 16;
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ2_0, value);

	media1_dvfs_check_div_done("step2a");

	DPU_UDELAY(1);

	media1_dvfs_check_intf_input_rpt("step2b");

	/* step3: split DIV and SWITCH config per clock path */

	/* clk_dpu_core: DIV config */
	value = 0;
	/*
	 * 0.8V: GPLL path div must be >= 3 to avoid over-frequency on the
	 * unselected clock path during SWITCH, otherwise clk_2sw may glitch.
	 */
	core_gpll_div = g_profile_table[profile].bits.clk_core_div;
	if (g_profile_table[profile].bits.volt_code >= DPU_080_VOLTAGE_CODE && core_gpll_div < 3)
		core_gpll_div = 3;
	value = MERGE_BITS(value, core_gpll_div, 4, 6);
	value = MERGE_BITS(value, 1, 0, 1);
	value |= 0x3F1 << 16;
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ0_0, value);

	value = 0;
	value = MERGE_BITS(value, g_profile_table[profile].bits.clk_core_div, 0, 6);
	value |= 0x3F << 16;
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ0_1, value);

	DPU_UDELAY(1);

	/* check clk_dpu_core DIV_DONE [17:16] == 2'b11 */
	value = DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTF_INPUT_RPT);
	if (((value >> 16) & 0x3) != 0x3)
		DPU_WARN("step3: clk_dpu_core DIV_DONE fail, INTF_INPUT_RPT=0x%x\n", value);

	/* clk_dpu_core: SWITCH config */
	value = 0;
	value = MERGE_BITS(value, g_profile_table[profile].bits.clk_core_sw, 1, 1);
	value |= 0x2 << 16;
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ0_0, value);

	DPU_UDELAY(1);

	/* check clk_dpu_core switch_ack [13:12] */
	value = DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTF_INPUT_RPT);
	if (((value >> 12) & 0x3) != (g_profile_table[profile].bits.clk_core_sw ? 0x2 : 0x1))
		DPU_WARN("step3: clk_dpu_core switch_ack fail, INTF_INPUT_RPT=0x%x\n", value);

	/* clk_dpu_noc_data: DIV config */
	value = 0;
	value = MERGE_BITS(value, g_profile_table[profile].bits.clk_noc_data_div, 4, 6);
	value = MERGE_BITS(value, 1, 0, 1);
	value |= 0x3F1 << 16;
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ1_0, value);

	value = 0;
	value = MERGE_BITS(value, g_profile_table[profile].bits.clk_noc_data_div, 0, 6);
	value |= 0x3F << 16;
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ1_1, value);

	DPU_UDELAY(1);

	/* check clk_dpu_noc_data DIV_DONE [19:18] == 2'b11 */
	value = DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTF_INPUT_RPT);
	if (((value >> 18) & 0x3) != 0x3)
		DPU_WARN("step3: clk_dpu_noc_data DIV_DONE fail, INTF_INPUT_RPT=0x%x\n", value);

	/* clk_dpu_noc_data: SWITCH config */
	value = 0;
	value = MERGE_BITS(value, g_profile_table[profile].bits.clk_noc_data_sw, 1, 1);
	value |= 0x2 << 16;
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ1_0, value);

	DPU_UDELAY(1);

	/* check clk_dpu_noc_data switch_ack [11:10] */
	value = DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTF_INPUT_RPT);
	if (((value >> 10) & 0x3) != (g_profile_table[profile].bits.clk_noc_data_sw ? 0x2 : 0x1))
		DPU_WARN("step3: clk_dpu_noc_data switch_ack fail, INTF_INPUT_RPT=0x%x\n", value);

	/* clk_dpu_noc_cfg: DIV config */
	value = 0;
	value = MERGE_BITS(value, g_profile_table[profile].bits.clk_noc_cfg_div, 4, 6);
	value = MERGE_BITS(value, 1, 0, 1);
	value |= 0x3F1 << 16;
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ2_0, value);

	value = 0;
	value = MERGE_BITS(value, g_profile_table[profile].bits.clk_noc_cfg_div, 0, 6);
	value |= 0x3F << 16;
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ2_1, value);

	DPU_UDELAY(1);

	/* check clk_dpu_noc_cfg DIV_DONE [21:20] == 2'b11 */
	value = DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTF_INPUT_RPT);
	if (((value >> 20) & 0x3) != 0x3)
		DPU_WARN("step3: clk_dpu_noc_cfg DIV_DONE fail, INTF_INPUT_RPT=0x%x\n", value);

	/* clk_dpu_noc_cfg: SWITCH config */
	value = 0;
	value = MERGE_BITS(value, g_profile_table[profile].bits.clk_noc_cfg_sw, 1, 1);
	value |= 0x2 << 16;
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ2_0, value);

	DPU_UDELAY(1);

	/* check clk_dpu_noc_cfg switch_ack [9:8] */
	value = DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTF_INPUT_RPT);
	if (((value >> 8) & 0x3) != (g_profile_table[profile].bits.clk_noc_cfg_sw ? 0x2 : 0x1))
		DPU_WARN("step3: clk_dpu_noc_cfg switch_ack fail, INTF_INPUT_RPT=0x%x\n", value);

	media1_dvfs_check_intf_input_rpt_sw("step3", profile);

	/* step4 */
	/* set unused pll_en to 0 & disable apb_wr_pll interface */
	value = 0;
	if (is_gpll_sel(profile))
		value |= BIT(1);
	if (is_ppllx_sel(profile))
		value |= BIT(2);
	value |= 0x6 << 16;
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_PLL, value);

	/* open clk_dpu_core clock */
	value = 0;
	if (g_profile_table[profile].bits.clk_core_sw == 0)
		value |= BIT(2); // GPLL
	else
		value |= BIT(3); // PPLLX
	value |= 0xC << 16;
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ0_0, value);

	/* open clk_dpu_noc_data clock */
	value = 0;
	if (g_profile_table[profile].bits.clk_noc_data_sw == 0)
		value |= BIT(2); // GPLL
	else
		value |= BIT(3); // PPLLX
	value |= 0xC << 16;
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ1_0, value);

	/* open clk_dpu_noc_cfg clock */
	value = 0;
	if (g_profile_table[profile].bits.clk_noc_cfg_sw == 0)
		value |= BIT(2); // GPLL
	else
		value |= BIT(3); // PPLLX
	value |= 0xC << 16;
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ2_0, value);

	/* step5 */
	/* disable apb_wr_pll interface */
	value = 1 << 16;
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ0_0, value);
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ1_0, value);
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ2_0, value);
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_PLL, value);

	media1_dvfs_check_div_done("step5");
}

static void media1_dvfs_profile_init(int profile)
{
	uint32_t value;

	value = 0;
	value = MERGE_BITS(value, profile, 1, 4);
	value = MERGE_BITS(value, 1, 0, 1);
	value |= 0x1f << 16;
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, INIT_PROFILE, value);

	value = 1 << 16;
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, INIT_PROFILE, value);
}

static int media1_dvfs_hw_vote_enable(void)
{
	int timeout = DVFS_HW_VOLT_TIMEOUT_US;
	uint32_t value;

	do {
		value = DPU_REG_READ_BARE(&g_dpu_dvfs_hw, DVFS_FSM_RPT) & 0x7f;
		if (value == 1)
			break;
		DPU_UDELAY(1);
		timeout--;
	} while (timeout > 0);

	if (!timeout) {
		DPU_ERROR("fatal error: wait dvfs idle vote timeout(enable hw)\n");
		return -EINVAL;
	}

	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, HW_VOTE_EN, 1);

	return 0;
}

static int media1_dvfs_hw_vote_disable(void)
{
	int timeout = DVFS_HW_VOLT_TIMEOUT_US;
	uint32_t value;

	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, HW_VOTE_EN, 0);

	do {
		value = DPU_REG_READ_BARE(&g_dpu_dvfs_hw, DVFS_FSM_RPT) & 0x7f;
		if (value == 1)
			break;
		DPU_UDELAY(1);
		timeout--;
	} while(timeout > 0);

	if (!timeout) {
		DPU_ERROR("fatal error: wait dvfs idle vote timeout(disable hw)\n");
		return -EINVAL;
	}

	return 0;
}

static int media1_dvfs_sw_vote_profile(int profile)
{
	int timeout = DVFS_SW_VOLT_TIMEOUT_US;
	int value;

	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, INTR_DPU_DVFS_DONE_MASK, BIT(0));

	/**
	 * SOFT_VOTE_PROFILE
	 * bit[4:1]: sw_profile_vote (BMRW)
	 * bit[0]: sw_profile_vld (W1P)
	 */
	value = 0;
	value = MERGE_BITS(value, profile, 1, 4);
	value |= 0x1e << 16;
	value = MERGE_BITS(value, 1, 0, 1);

	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_VOTE_PROFILE, value);

	do {
		value = DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTR_DPU_DVFS_DONE_MASK);
		if (value & BIT(0))
			break;
		DPU_UDELAY(1);
		timeout--;
	} while (timeout > 0);

	if (!timeout) {
		DPU_ERROR("fatal error: sw vote timeout\n");
		return -EINVAL;
	}

	return 0;
}

static void media1_dvfs_update_base_profile(int profile)
{
	uint32_t value;

	value = DPU_REG_READ_BARE(&g_dpu_dvfs_hw, DPU_DVFS_CFG);
	value = MERGE_BITS(value, profile, 25, 4);

	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, DPU_DVFS_CFG, value);
}

void dpu_hw_media1_dvfs_profile_set(int profile)
{
	DPU_DEBUG("+\n");

	if (!g_dpu_dvfs_initialized) {
		DPU_WARN("dpu dvfs not initialized");
		return;
	}

	if (profile < 0 || profile >= DVFS_PROFILE_MAX_NUM) {
		DPU_WARN("profile %d is invalid", profile);
		return;
	}

	media1_dvfs_sw_vote_profile(profile);
	DPU_DEBUG("- profile = %d\n", profile);
}

void dpu_hw_media1_dvfs_init(int profile, int volt)
{
	int volt_code;
	struct avs_val_info avs_val_info;
	struct dpu_update_profile_table_info update_profile_table_info;

	if (g_dpu_dvfs_initialized) {
		DPU_WARN("dpu dvfs has been initialized");
		return;
	}

	if (profile < 0 || profile >= DVFS_PROFILE_MAX_NUM) {
		DPU_WARN("profile %d is invalid", profile);
		return;
	}

	if (volt >= DPU_AVS_VOLT_MIN && volt <= DPU_AVS_VOLT_MAX) {
		DPU_INFO("dvfs volt=%d\n", volt);
		volt_code = (volt - 500) / 5 + 0x2E;
	} else {
		volt_code = g_profile_table[profile].bits.volt_code;
	}

	dpu_hw_media1_dvfs_avs_val_get(&avs_val_info);
	update_profile_table_info.update_mode_sel = DPU_PROFILE_TABLE_UPDATE_BY_AVS_INIT;
	update_profile_table_info.avs_val_info = avs_val_info;
	dpu_hw_media1_dvfs_profile_table_update(&update_profile_table_info);

	media1_dvfs_clk_open();
	media1_dvfs_base_cfg(profile);
	media1_dvfs_bypass(true); // bypass auto_cg first, unbypass after stable
	media1_dvfs_volt_freq_init();
	media1_dvfs_profile_table_init();
	media1_dvfs_volt_cfg(volt_code);
	media1_dvfs_freq_cfg(profile);
	media1_dvfs_profile_init(profile);

	g_dpu_dvfs_initialized = true;
}

static void media1_dvfs_reset(void)
{
	/* FREQ0: enable clock software config path */
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ0_0, 0x00010001);
	/* FREQ0: enable clock gating */
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ0_0, 0x000c000c);
	/* FREQ0: switch to side 0 */
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ0_0, 0x00020000);
	/* FREQ0: config gpll path div to f */
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ0_0, 0x00f000f0);
	/* FREQ0_1: config ppll path div to f */
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ0_1, 0x000f000f);
	/* FREQ0: disable clock software config path */
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ0_0, 0x00010000);

	/* FREQ1: enable clock software config path */
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ1_0, 0x00010001);
	/* FREQ1: enable clock gating */
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ1_0, 0x000c000c);
	/* FREQ1: switch to side 0 */
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ1_0, 0x00020000);
	/* FREQ1: config gpll path div to f */
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ1_0, 0x00f000f0);
	/* FREQ1_1: config ppll path div to f */
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ1_1, 0x000f000f);
	/* FREQ1: disable clock software config path */
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ1_0, 0x00010000);

	/* FREQ2: enable clock software config path */
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ2_0, 0x00010001);
	/* FREQ2: enable clock gating */
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ2_0, 0x000c000c);
	/* FREQ2: switch to side 0 */
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ2_0, 0x00020000);
	/* FREQ2: config gpll path div to f */
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ2_0, 0x00f000f0);
	/* FREQ2_1: config ppll path div to f */
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ2_1, 0x000f000f);
	/* FREQ2: disable clock software config path */
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, SOFT_CONTTRL_FREQ2_0, 0x00010000);

	DPU_UDELAY(3);
}

void dpu_hw_media1_dvfs_deinit(void)
{
	if (!g_dpu_dvfs_initialized) {
		DPU_WARN("dpu dvfs has not been initialized");
		return;
	}

	media1_dvfs_volt_cfg(DPU_POWER_OFF_VOLTAGE_CODE);
	media1_dvfs_pll_close();
	media1_dvfs_reset();
	media1_dvfs_clk_close();

	g_dpu_dvfs_initialized = false;
}

int dpu_hw_media1_dvfs_enable(void)
{
	int ret = 0;

	ret = media1_dvfs_hw_vote_enable();
	if (ret)
		DPU_ERROR("media1 dvfs hw vote enable fail\n");

	return ret;
}

int dpu_hw_media1_dvfs_disable(void)
{
	int ret = 0;
	int profile;
	int value;

	ret = media1_dvfs_hw_vote_disable();
	if (ret)
		DPU_ERROR("media1 dvfs hw vote disable fail\n");

	/* read base profile */
	value = DPU_REG_READ_BARE(&g_dpu_dvfs_hw, DPU_DVFS_CFG);
	profile = GET_BITS_VAL(value, 25, 4);

	DPU_DEBUG("base profile: %d\n", profile);

	/* SW vote to BASE profile */
	ret = media1_dvfs_sw_vote_profile(profile);
	if (ret) {
		DPU_ERROR("media1 dvfs sw vote profile %d fail\n", profile);
		return ret;
	}

	return ret;
}

int dpu_hw_media1_dvfs_base_profile_update(int profile)
{
	int ret = 0;

	if (profile < 0 || profile >= DVFS_PROFILE_MAX_NUM) {
		DPU_WARN("profile %d is invalid", profile);
		return -EINVAL;
	}

	ret = media1_dvfs_sw_vote_profile(profile);
	if (ret) {
		DPU_ERROR("media1 dvfs sw vote profile %d fail\n", profile);
		return ret;
	}

	PERF_DEBUG("media1 dvfs sw vote profile %d success\n", profile);

	media1_dvfs_update_base_profile(profile);

	return ret;
}

void dpu_hw_media1_dvfs_idle_profile_update(int profile)
{
	if (profile < 0 || profile >= DVFS_PROFILE_MAX_NUM) {
		DPU_WARN("profile %d is invalid", profile);
		return;
	}

	media1_dvfs_idle_gear_cfg(profile);
}

void dpu_hw_media1_dvfs_volt_dump(int cnt)
{
	int i = 0;
	uint32_t volt_reg_val;
	uint32_t reg;

	if (!g_dpu_dvfs_hw.vaddr) {
		DPU_ERROR("media1 dvfs vaddr is null\n");
		return;
	}

	for (i = 0; i <= cnt; i++) {
		DPU_INFO("media1 dvfs 0x1008 (INTR_DPU_DVFS_TIMEOUT_MASK_RAW) is 0x%x\n",
				DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTR_DPU_DVFS_TIMEOUT_MASK_RAW));
		DPU_INFO("media1 dvfs 0x1028 (DVFS_FSM_RPT) is 0x%x\n",
				DPU_REG_READ_BARE(&g_dpu_dvfs_hw, DVFS_FSM_RPT));
		DPU_INFO("media1 dvfs 0x102c (DVS_FSM_RPT) is 0x%x\n",
				DPU_REG_READ_BARE(&g_dpu_dvfs_hw, DVS_FSM_RPT));
		DPU_INFO("media1 dvfs 0x1030 (DFS_FSM_RPT0) is 0x%x\n",
				DPU_REG_READ_BARE(&g_dpu_dvfs_hw, DFS_FSM_RPT0));
		DPU_INFO("media1 dvfs 0x1034 (DFS_FSM_RPT1) is 0x%x\n",
				DPU_REG_READ_BARE(&g_dpu_dvfs_hw, DFS_FSM_RPT1));
		DPU_INFO("media1 dvfs 0x1038 (DPU_DVFS_IDLE) is 0x%x\n",
				DPU_REG_READ_BARE(&g_dpu_dvfs_hw, DPU_DVFS_IDLE));
		DPU_INFO("media1 dvfs 0x103c (INTF_INPUT_RPT) is 0x%x\n",
				DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTF_INPUT_RPT));
		DPU_INFO("media1 dvfs 0x1040 (INTF_OUTPUT_PLLEN_RPT) is 0x%x\n",
				DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTF_OUTPUT_PLLEN_RPT));
		DPU_INFO("media1 dvfs 0x1044 (INTF_OUTPUT_TODPU_RPT) is 0x%x\n",
				DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTF_OUTPUT_TODPU_RPT));
		DPU_INFO("media1 dvfs 0x1048 (INTF_OUTPUT_CLK0_RPT) is 0x%x\n",
				DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTF_OUTPUT_CLK0_RPT));
		DPU_INFO("media1 dvfs 0x104c (INTF_OUTPUT_CLK1_RPT) is 0x%x\n",
				DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTF_OUTPUT_CLK1_RPT));
		DPU_INFO("media1 dvfs 0x1050 (INTF_OUTPUT_CLK2_RPT) is 0x%x\n",
				DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTF_OUTPUT_CLK2_RPT));
		DPU_INFO("media1 dvfs 0x1054 (INTF_OUTPUT_VOLT_RPT) is 0x%x\n",
				DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTF_OUTPUT_VOLT_RPT));
		DPU_INFO("media1 dvfs 0x1058 (INTF_OUTPUT_MEMVVOLT_RPT) is 0x%x\n",
				DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTF_OUTPUT_MEMVVOLT_RPT));
		DPU_INFO("media1 dvfs 0x105c (PROFILE_RPT) is 0x%x\n",
				DPU_REG_READ_BARE(&g_dpu_dvfs_hw, PROFILE_RPT));
	}

	for (i = 0; i < DVFS_PROFILE_MAX_NUM; i++)
  		DPU_INFO("profile[%d]: reg=0x%08x volt_code=0x%02x\n", i,
			g_profile_table[i].reg_value, g_profile_table[i].bits.volt_code);

	reg = DPU_REG_READ_BARE(&g_dpu_dvfs_hw, DPU_DVFS_CFG);
	volt_reg_val = (reg >> 25) & ((1u << 4) - 1u);
	DPU_INFO("cur volt reg val is 0x%x\n", volt_reg_val);
}

void dpu_hw_media1_dvfs_timeout_handler(void)
{
	uint32_t value;
	int profile;

	/* step1. query DVFS timeout irq */
	DPU_INFO("dpu dvfs 0x1008 (INTR_DPU_DVFS_TIMEOUT_MASK_RAW) is 0x%x\n",
			DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTR_DPU_DVFS_TIMEOUT_MASK_RAW));
	DPU_INFO("dpu dvfs 0x1014 (INTR_DPU_DVFS_TIMEOUT_MASK_STATUS) is 0x%x\n",
			DPU_REG_READ_BARE(&g_dpu_dvfs_hw, INTR_DPU_DVFS_TIMEOUT_MASK_STATUS));

	/* step2. query PLL debug status */
	DPU_INFO("peri_crg 0x335c (PPLL0_DEBUG_STATE) is 0x%x\n",
			DPU_REG_READ_BARE(&g_peri_crg_hw, PPLL0_DEBUG_STATE));
	DPU_INFO("peri_crg 0x3330 (PPLL0_VOTE_CFG) is 0x%x\n",
			DPU_REG_READ_BARE(&g_peri_crg_hw, PPLL0_VOTE_CFG));
	DPU_INFO("peri_crg 0x19ec (CLKST14) is 0x%x\n",
			DPU_REG_READ_BARE(&g_peri_crg_hw, CLKST14));
	DPU_INFO("peri_crg 0x30b0 (RST8) is 0x%x\n",
			DPU_REG_READ_BARE(&g_peri_crg_hw, RST8));
	DPU_INFO("peri_crg 0x040c (PPLL0_VOTE_MASK) is 0x%x\n",
			DPU_REG_READ_BARE(&g_peri_crg_hw, PPLL0_VOTE_MASK));
	DPU_INFO("peri_crg 0x332c (GPLL_DEBUG_STATE) is 0x%x\n",
			DPU_REG_READ_BARE(&g_peri_crg_hw, GPLL_DEBUG_STATE));
	DPU_INFO("peri_crg 0x3300 (GPLL_VOTE_CFG) is 0x%x\n",
			DPU_REG_READ_BARE(&g_peri_crg_hw, GPLL_VOTE_CFG));
	DPU_INFO("peri_crg 0x0398 (INTR_STATUS_PLL) is 0x%x\n",
			DPU_REG_READ_BARE(&g_peri_crg_hw, INTR_STATUS_PLL));

	/* step3. read profile */
	value = DPU_REG_READ_BARE(&g_dpu_dvfs_hw, PROFILE_RPT);
	profile = value & 0xF;

	/* step4. sw config voltage */
	media1_dvfs_volt_cfg(g_profile_table[profile].bits.volt_code);

	/* step5. sw config frequency */
	media1_dvfs_freq_cfg(profile);

	/* step6. sw config profile */
	media1_dvfs_profile_init(profile);

	/* step7. clear DVFS timeout irq */
	value = 0;
	value = MERGE_BITS(value, 0xF, 0, 4);
	DPU_REG_WRITE_BARE(&g_dpu_dvfs_hw, INTR_DPU_DVFS_TIMEOUT_MASK_RAW, value);
}
