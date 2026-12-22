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
#ifndef __XR_COMMON_HW_DVS_H__
#define __XR_COMMON_HW_DVS_H__

#include <linux/types.h>
#include <linux/of.h>
#include "xr-dvfs-vote.h"
#include "dvs_resource.h"

#define MAX_DVS_PROT_STRLEN   64

struct dvs_channel {
	unsigned int      channel_id;
	void __iomem      *reg_base;
	unsigned int      volt_level;
	unsigned int      record_reg_offset;
	unsigned int      record_mask;
	unsigned int      record_shift;
	struct list_head  chan_list;
};

struct dvs_config {
	void __iomem      *reg_base;
	unsigned int      lowtemp_offset;
	unsigned int      lowtemp_mask;
	unsigned int      lowtemp_shift;
	unsigned int      dvs_timeout_irq;
};

struct dvs_mntn {
	void __iomem      *reg_base;
	unsigned int      volt_level_fixed;
	unsigned int      fixed_volt_offset;
	unsigned int      fixed_volt_mask;
	unsigned int      fixed_volt_shift;
};

struct ddr_vote_config {
	unsigned int      vote_valid;
	unsigned int      vote_channel;
	unsigned int      vote_type;
	unsigned int      vote_val;
};

int dvs_is_low_temperature(const struct dvs_config *const dvs_cfg);
void dvs_per_vote_record(const struct dvs_channel *const dvs_channel,
			const struct dvs_config *const dvs_cfg);
int dvs_get_base(const struct device_node *const np, void __iomem **base);

void dvs_excep_dump(void __iomem *base);
int dvs_write(struct dvs_hw *hw, uint8_t data);
int dvs_wait_ack(struct dvs_hw *hw);
int dvs_get_cur_state(struct dvs_hw *hw, uint32_t *data);
unsigned int get_volt_by_volt_level(unsigned int dev_id, unsigned int level);
int dvs_set_volt_hw_cfg(unsigned int base, struct dvfs_volt_vote *vote_inst,
	unsigned int volt_level);
void clr_dvs_intr(void __iomem *base);
void unmask_dvs_intr(void __iomem *base);

#endif /* __XR_COMMON_HW_DVS_H__ */
