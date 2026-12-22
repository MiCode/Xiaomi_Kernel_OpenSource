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
#ifndef __XR_DVFS_PRIVATE_H__
#define __XR_DVFS_PRIVATE_H__

#include "clk_resource.h"
#include "pmu_common_resource.h"
#include <linux/types.h>

enum {
	MEDIA_DVFS_VOTE,
	PERI_DVFS_VOTE,
	MAX_DVFS_VOTE
};

/* target volt exceeds lowtemp limit volt */
#define ELOW_TEMP       0xE333
/* target volt exceeds the fixed volt */
#define EFIXED_VOLT     0xE334

#define MAX_CHANNEL_NUM                 8

#define FREQ_CONVERSION_COEFF           1000

#define MAX_PROPERTY_STRLEN             64
#define MNTN_REG_MASK                   0xffff

#define max_value(v1, v2)               ((v1) > (v2) ? (v1) : (v2))

struct dvs_dump_info {
	const char *info_name;
	unsigned int offset;
	unsigned int data;
};

struct dvs_cfg_info {
	unsigned int dvs_intr;
	unsigned int dvs_intr_mask;
	unsigned int dvs_intr_raw;
	unsigned int dvs_intr_raw_clr;
	unsigned int dvs_intr_timeout_unmask;
	unsigned int dvs_ack_1;
	unsigned int dvs_ack_2;
	unsigned int dvs_req_offset;
	unsigned int dvs_req_mask;
	unsigned int dvs_req_vld_mask;
	bool is_vld_need_clr;
	bool is_vld_dac_code;
	bool is_vld_vote_zone;
	unsigned int mpmic_dac_step;
	unsigned int mpmic_dac_base;
	unsigned int cpmic_dac_step;
	unsigned int cpmic_dac_base;
	unsigned int dvs_cur_state;
	struct dvs_dump_info *dump_info;
	unsigned int dvs_dump_size;
};

#endif /* __XR_DVFS_PRIVATE_H__ */
