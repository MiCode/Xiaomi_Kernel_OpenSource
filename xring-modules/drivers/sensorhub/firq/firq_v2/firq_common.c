// SPDX-License-Identifier: GPL-2.0-only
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
#include <linux/bitops.h>
#include <linux/clk.h>
#include <linux/debugfs.h>
#include <linux/delay.h>
#include <linux/err.h>
#include <linux/interrupt.h>
#include <linux/io.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/pm.h>
#include <linux/devm-helpers.h>
#include <asm/io.h>
#include "firq_private.h"
#include <soc/xring/sensorhub/shub_boot_prepare.h>

#define BMRW_REGISTER_SHIFT 16

void firq_intr_clear(void __iomem *base, uint32_t trigger_reg, int chan)
{
	u32 reg = (1 << (chan + BMRW_REGISTER_SHIFT));

	writel(reg, base + trigger_reg);
}

void firq_recv_message_worker(struct work_struct *work)
{
	struct firq_chan_s *firq_dev = container_of(work, struct firq_chan_s, work);

	if (firq_dev->recv_callback != NULL)
		firq_dev->recv_callback(firq_dev->data_addr, firq_dev->data_len);
}

int firq_cb_register(struct firq_dev_s *firq_dev_chans, int chan, firq_recv_callback_t recv_callback)
{
	int chan_num = firq_dev_chans->channel_num;

	if (chan < 0 || chan >= chan_num) {
		pr_err("chan number[%d] is invalid\n", chan);
		return -ERANGE;
	}

	if (recv_callback == NULL) {
		pr_err("recv_callback is null\n");
		return -EINVAL;
	}

	if (firq_dev_chans->devs[chan].recv_callback != NULL)
		pr_info("This channel[%d] has already registered callback function\n", chan);

	firq_dev_chans->devs[chan].recv_callback = recv_callback;

	return 0;
}

int firq_cb_unregister(struct firq_dev_s *firq_dev_chans, int chan)
{
	int chan_num = firq_dev_chans->channel_num;

	if (chan < 0 || chan >= chan_num) {
		pr_err("chan number[%d] is invalid\n", chan);
		return -ERANGE;
	}

	firq_dev_chans->devs[chan].recv_callback = NULL;
	return 0;
}
