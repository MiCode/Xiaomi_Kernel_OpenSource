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

static struct dvs_dump_info g_dumpinfo[] = {
	{"CUR_STATE", DVS_VDDP_STATE, 0},
	{"FSM_STATE", DVS_FSM_STATE, 0},
	{"VDDP_FSM_STATE", DVS_VDDP_FSM_STATE, 0},
	{"VOLT_REQ_0", DVS_VOLT_REQ_0, 0},
	{"VOLT_REQ_1", DVS_VOLT_REQ_1, 0},
	{"VOLT_REQ_2", DVS_VOLT_REQ_2, 0},
	{"VOLT_REQ_3", DVS_VOLT_REQ_3, 0},
	{"VOLT_REQ_4", DVS_VOLT_REQ_4, 0},
	{"VOLT_REQ_5", DVS_VOLT_REQ_5, 0},
	{"SW_STATE_ACK", DVS_SW_STATE_ACK5_0, 0},
	{"ENABLE_0", DVS_SW_BYPASS_ENABLE_0, 0},
	{"TIMEOUT_IRQ_INT", DVS_INTR_TIMEOUT_VIRTUAL_RET, 0},
};

static struct dvs_cfg_info g_dvs_cfg = {
	.dvs_intr = DVS_INTR_TIMEOUT_VIRTUAL_RET,
	.dvs_intr_mask = DVS_INTR_TIMEOUT_VIRTUAL_RET_INTR_VDDP_PRE_TIMEOUT_MASK,
	.dvs_intr_raw = DVS_VDDP_INTR_OVERTIME,
	.dvs_intr_raw_clr = 0x50005,
	.dvs_intr_timeout_unmask = 0x20002,
	.dvs_ack_1 = DVS_SW_STATE_ACK5_0,
	.dvs_ack_2 = DVS_SW_STATE_ACK_11_6,
	.dvs_req_offset = DVS_VOLT_REQ_0,
	.dvs_req_mask = DVS_VOLT_REQ_0_SW_VOLT0_DATA_MASK,
	.dvs_req_vld_mask = 0,
	.is_vld_need_clr = false,
	.is_vld_dac_code = false,
	.is_vld_vote_zone = true,
	.mpmic_dac_step = 0,
	.mpmic_dac_base = 0,
	.cpmic_dac_step = CPMIC_VOLT_STEP,
	.cpmic_dac_base = CPMIC_BASE_VOLT,
	.dvs_cur_state = DVS_VDDP_STATE,
	.dump_info = g_dumpinfo,
	.dvs_dump_size = ARRAY_SIZE(g_dumpinfo),
};

struct dvs_cfg_info *get_dvs_cfg(void)
{
	return &g_dvs_cfg;
}

unsigned int get_pmd_volt_code(unsigned int vote_id, unsigned int level)
{
	(void)vote_id;
	(void)level;
	return 0;
}
EXPORT_SYMBOL_GPL(get_pmd_volt_code);

void set_pmd_volt_code(unsigned int vote_id, unsigned int level,
	unsigned int code)
{
	(void)vote_id;
	(void)level;
	(void)code;
}
EXPORT_SYMBOL_GPL(set_pmd_volt_code);
