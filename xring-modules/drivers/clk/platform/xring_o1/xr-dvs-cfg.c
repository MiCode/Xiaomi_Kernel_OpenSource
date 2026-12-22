// SPDX-License-Identifier: GPL-2.0-only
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
#include "xr-dvs-cfg.h"
#include <linux/kernel.h>
#include <linux/types.h>
#include <dt-bindings/xring/platform-specific/dvs.h>
#include <dt-bindings/xring/xr-clk-vote.h>
#include "pmu_common_resource.h"

static struct dvs_dump_info g_dumpinfo[] = {
	{"CUR_STATE", DVS_CUR_STATE, 0},
	{"VOLT_REQ_0", DVS_VOLT_REQ_0, 0},
	{"VOLT_REQ_1", DVS_VOLT_REQ_1, 0},
	{"VOLT_REQ_2", DVS_VOLT_REQ_2, 0},
	{"VOLT_REQ_3", DVS_VOLT_REQ_3, 0},
	{"VOLT_REQ_4", DVS_VOLT_REQ_4, 0},
	{"VOLT_REQ_5", DVS_VOLT_REQ_5, 0},
	{"SW_STATE_ACK", DVS_SW_STATE_ACK, 0},
	{"ENABLE", DVS_ENABLE, 0},
	{"TIMEOUT_IRQ_INT_RAW", DVS_INTR_TIMEOUT_IRQ_INT_RAW, 0},
	{"TIMEOUT_IRQ_INT_STATUS", DVS_INTR_TIMEOUT_IRQ_INT_STATUS, 0},
	{"SW_INITIAL_0", DVS_SW_INITIAL_0, 0},
	{"SW_INITIAL_1", DVS_SW_INITIAL_1, 0},
	{"STATE_1", DVS_STATE_1, 0},
};

static struct dvs_cfg_info g_dvs_cfg = {
	.dvs_intr = DVS_INTR_TIMEOUT_IRQ_INT_STATUS,
	.dvs_intr_mask = DVS_INTR_TIMEOUT_IRQ_INT_STATUS_INTR_TIMEOUT_IN_STATUS_MASK,
	.dvs_intr_raw = DVS_INTR_TIMEOUT_IRQ_INT_RAW,
	.dvs_intr_raw_clr = 0x1,
	/* o1 open timeout intr unmask in lpctrl dvs init */
	.dvs_intr_timeout_unmask = 0,
	.dvs_ack_1 = DVS_SW_STATE_ACK,
	.dvs_ack_2 = DVS_SW_STATE_ACK_1,
	.dvs_req_offset = DVS_VOLT_REQ_0,
	.dvs_req_mask = DVS_VOLT_REQ_0_SW_VOLT_REQ_0_MASK,
	.dvs_req_vld_mask = 0x1,
	.is_vld_need_clr = true,
	.is_vld_dac_code = true,
	.is_vld_vote_zone = false,
	.mpmic_dac_step = MPMIC_DAC_CODE_VOLT_STEP,
	.mpmic_dac_base = MPMIC_DAC_CODE_VOLT_BASE,
	.cpmic_dac_step = CPMIC_DAC_CODE_STEP_MEDIA,
	.cpmic_dac_base = CPMIC_DAC_CODE_BASE_MEDIA,
	.dvs_cur_state = DVS_CUR_STATE,
	.dump_info = g_dumpinfo,
	.dvs_dump_size = ARRAY_SIZE(g_dumpinfo),
};

static unsigned int g_pmd_volt_table[CLK_MAX_VOTE_ID][VOLT_LEVEL_MAX] = {
	[CLK_DPUCORE0_VOTE_ID] = { 600, 650, 750, 0 }, /* dpucore0 mv */
	[CLK_DPUVEU_VOTE_ID] = { 600, 650, 750, 0 },   /* dpuveu mv */
	[CLK_VDEC_VOTE_ID] = { 600, 650, 750, 0 },     /* vdec mv */
	[CLK_ISPFUNC1_VOTE_ID] = { 600, 650, 750, 0 }, /* isp1 mv */
	[CLK_ISPFUNC2_VOTE_ID] = { 600, 650, 750, 0 }, /* isp2 mv */
	[CLK_ISPFUNC3_VOTE_ID] = { 600, 650, 750, 0 }, /* isp3 mv */
	[CLK_VENC_VOTE_ID] = { 600, 650, 750, 0 },     /* venc mv */
	[CLK_OCM_VOTE_ID] = { 600, 650, 700, 800 }, /* ocm mv */
};

struct dvs_cfg_info *get_dvs_cfg(void)
{
	return &g_dvs_cfg;
}

unsigned int get_pmd_volt_code(unsigned int vote_id, unsigned int level)
{
	if (vote_id >= CLK_MAX_VOTE_ID || level >= VOLT_LEVEL_MAX)
		return 0;

	return g_pmd_volt_table[vote_id][level];
}
EXPORT_SYMBOL_GPL(get_pmd_volt_code);

void set_pmd_volt_code(unsigned int vote_id, unsigned int level,
	unsigned int code)
{
	if (vote_id >= CLK_MAX_VOTE_ID || level >= VOLT_LEVEL_MAX)
		return;

	g_pmd_volt_table[vote_id][level] = code;
}
EXPORT_SYMBOL_GPL(set_pmd_volt_code);
