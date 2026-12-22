/* SPDX-License-Identifier: GPL-2.0-only
 *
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

#ifndef XR_AUDIO_TIMER_H_
#define XR_AUDIO_TIMER_H_

#define TIMESTAMP_USEC_PER_SEC			(1000000)
#define TIMESTAMP_NSEC_PER_SEC			(1000000000)

struct time_stamp_s {
	uint64_t sec;
	uint64_t usec;
};

void get_adsp_time(void);
void get_utc_time(void);

#endif //_XR_AUDIO_TIMER_H_
