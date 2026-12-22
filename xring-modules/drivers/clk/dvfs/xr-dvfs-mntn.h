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
#ifndef __XR_CLK_DVFS_MNTN_H__
#define __XR_CLK_DVFS_MNTN_H__

#include "xr-dvfs-vote.h"
#include <linux/irqreturn.h>

#if IS_ENABLED(CONFIG_XRING_CLK_DVFS_MNTN)
void trace_dvfs_point(struct dvfs_volt_vote *vote_inst, unsigned int cur_volt_level,
	unsigned int target_volt_level);
irqreturn_t dvs_timeout_interrupt_handle(int irq, void *dev);
int dvs_timeout_workqueue_init(struct device *dev, const char *devname,
			unsigned int irq_num, unsigned int base_id);
void dvs_timeout_workqueue_exit(unsigned int base_id);
#else
static inline void trace_dvfs_point(struct dvfs_volt_vote *vote_inst, unsigned int cur_volt_level,
	unsigned int target_volt_level) { return; }
static inline irqreturn_t dvs_timeout_interrupt_handle(int irq, void *dev) { return IRQ_HANDLED; }
static inline int dvs_timeout_workqueue_init(struct device *dev, const char *devname,
			unsigned int irq_num, unsigned int base_id) { return 0; }
static inline void dvs_timeout_workqueue_exit(unsigned int base_id) { return; }
#endif

#endif /* __XR_CLK_DVFS_MNTN_H__ */
