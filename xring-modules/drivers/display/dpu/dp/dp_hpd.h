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

#ifndef _DP_HPD_H_
#define _DP_HPD_H_

#include <linux/workqueue.h>
#include <linux/completion.h>

/**
 * dp_hpd - dp hpd structure
 * @display: the pointer of dp display
 * @hpd_irq: hpd irq number
 * @last_irq_time: the time of irq trigger
 * @irq_downgrade_flag: if a irq triggered serval times, need to downgrade link_rate
 * @irq_reconn_flag: if a irq is triggered and required to re-training
 * @lock: to protect hardware config shared with hpd and frame commit
 */
struct dp_hpd {
	struct dp_display *display;

	/* task, worker and work for hpd uevent report work */
	struct task_struct *worker_task;
	struct kthread_worker worker;
	struct kthread_delayed_work delayed_work;

	int hpd_irq;

	ktime_t last_irq_time;

	/* used to record the panel_id which trigger a hpd irq */
	u32 panel_id;
	bool irq_downgrade_flag;
	bool irq_reconn_flag;

	struct completion off_completed;
};

/**
 * dp_hpd_handle_event - function for handling dp hpd irq
 * @hpd: the pointer of dp hpd
 * @hpd_event: hpd is high or low
 */
void dp_hpd_handle_event(struct dp_hpd *hpd, enum dp_hpd_event hpd_event);

void dp_hpd_reconnect(struct dp_display *display);

/**
 * dp_hpd_init - init dp hpd module
 * @display: dp display pointer
 * @hpd: the returned dp hpd instance pointer
 *
 * Return: zero on success, -errno on failure
 */
int dp_hpd_init(struct dp_display *display, struct dp_hpd **hpd);

/**
 * dp_hpd_deinit - deinit dp hpd module
 * @hpd: the dp hpd instance pointer
 */
void dp_hpd_deinit(struct dp_hpd *hpd);

#endif /* _DP_HPD_H_ */
