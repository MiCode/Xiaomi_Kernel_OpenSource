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

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/of.h>
#include <linux/of_device.h>
#include <linux/rtc.h>

#include "soc/xring/xr_timestamp.h"
#include "xr-audio-timer.h"
#include "xr-audio-log.h"

void get_adsp_time(void)
{
	uint64_t nsec;
	struct time_stamp_s sys_time;

	nsec = xr_timestamp_gettime();
	if (nsec <= 0)
		return;

	sys_time.sec = nsec / TIMESTAMP_NSEC_PER_SEC;
	sys_time.usec = (nsec % TIMESTAMP_NSEC_PER_SEC) * TIMESTAMP_USEC_PER_SEC;

	AUD_LOG_INFO(AUD_COMM, "[%llu.%06llu]", sys_time.sec, sys_time.usec);
}
EXPORT_SYMBOL(get_adsp_time);

void get_utc_time(void)
{
	struct timespec64 tv;
	struct rtc_time tm;

	ktime_get_real_ts64(&tv);
	rtc_time64_to_tm(tv.tv_sec, &tm);

	/* system time = utc time + 8 hours */
	AUD_LOG_INFO(AUD_COMM, "UTC time: [%04d-%02d-%02d %02d:%02d:%02d.%06lu]",
			tm.tm_year+1900,
			tm.tm_mon + 1, tm.tm_mday,
			tm.tm_hour, tm.tm_min,
			tm.tm_sec, tv.tv_nsec / 1000);
}
EXPORT_SYMBOL(get_utc_time);

/* Module information */
MODULE_DESCRIPTION("XRING AUDIO TIMER");
MODULE_LICENSE("Dual BSD/GPL");
