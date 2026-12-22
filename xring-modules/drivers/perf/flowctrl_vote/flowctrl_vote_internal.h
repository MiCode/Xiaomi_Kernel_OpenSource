/* SPDX-License-Identifier: GPL-2.0-only
 *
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
#ifndef __XRING_FLOWCTRL_VOTE_INTERNAL_H__
#define __XRING_FLOWCTRL_VOTE_INTERNAL_H__

#include <linux/io.h>
#include <linux/kernel.h>
#include <linux/types.h>
#include <linux/platform_device.h>

#define FLOWCTRL_VOTE_IOCTRL_CMD	0x6C6C0001

enum flowctrl_vote_id {
	VOTE_DEFAULT = 0,
	VOTE_BENCHMARK = 1,
	VOTE_MAX_MODE
};

union flowctrl_vote_info {
	unsigned long value;
	struct {
		unsigned int vote_id;
		unsigned int vote_bw;
	} data;
};

int xring_flowctrl_vote_process(unsigned int vote_id);
int xring_flowctrl_vote_platform_init(struct platform_device *pdev);
void xring_flowctrl_vote_platform_exit(void);

#endif /* __XRING_FLOWCTRL_VOTE_INTERNAL_H__ */
