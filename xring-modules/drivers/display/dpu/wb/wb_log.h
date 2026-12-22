/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2026 XiaoMi, Inc.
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

#ifndef _WB_LOG_H_
#define _WB_LOG_H_

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/time.h>

/* WB log levels */
enum {
	WB_LOG_LEVEL_NONE = 0,
	WB_LOG_LEVEL_ERROR = 1,
	WB_LOG_LEVEL_WARNING = 2,
	WB_LOG_LEVEL_INFO = 3,
	WB_LOG_LEVEL_DEBUG = 4,
};

/* Global debug control variable */
extern int g_wb_msg_level;
extern unsigned long g_wb_lp_en;

/* Main logging macros with func and line info */
#define WB_LOG(level, msg, ...) \
	do { \
		if ((level) <= WB_LOG_LEVEL_DEBUG && (g_wb_msg_level >= (level))) { \
			pr_info("[WB-%c]: %s:%d: " msg, \
				(level) == WB_LOG_LEVEL_DEBUG ? 'D' : \
				(level) == WB_LOG_LEVEL_INFO ? 'I' : \
				(level) == WB_LOG_LEVEL_WARNING ? 'W' : 'E', \
				__func__, __LINE__, ## __VA_ARGS__); \
		} \
	} while (0)

/* Convenience macros for common usage */
#define WB_DEBUG(msg, ...) \
	WB_LOG(WB_LOG_LEVEL_DEBUG, msg, ## __VA_ARGS__)

#define WB_INFO(msg, ...) \
	WB_LOG(WB_LOG_LEVEL_INFO, msg, ## __VA_ARGS__)

#define WB_WARN(msg, ...) \
	WB_LOG(WB_LOG_LEVEL_WARNING, msg, ## __VA_ARGS__)

#define WB_ERROR(msg, ...) \
	WB_LOG(WB_LOG_LEVEL_ERROR, msg, ## __VA_ARGS__)

/* Validation functions with logging */
#define wb_check_and_return(condition, ret, msg, ...) \
	do { \
		if (condition) { \
			WB_ERROR(msg, ##__VA_ARGS__); \
			return ret; \
		} \
	} while (0)

#define wb_check_and_no_retval(condition, msg, ...) \
	do { \
		if (condition) { \
			WB_ERROR(msg, ##__VA_ARGS__); \
			return; \
		} \
	} while (0)

/* Performance timing macros */
static inline void wb_get_timestamp(u64 *start_ns)
{
	*start_ns = ktime_get_mono_fast_ns();
}

#define WB_TRACE_TS_BEGIN(start_ns) wb_get_timestamp(start_ns)

#define WB_TRACE_TS_END(start_ns, msg) \
	do { \
		u64 end_ns; \
		wb_get_timestamp(&end_ns); \
		WB_INFO("%s timediff=%llu us", msg, div_u64(end_ns - *start_ns, 1000)); \
	} while (0)

/**
 * wb_outp32 - Write 32-bit value to wb register
 * @priv: wb private data structure
 * @offset: Register offset from base address
 * @val: 32-bit value to write
 *
 * Writes a value to the specified wb register.
 */
#define wb_outp32(priv, offset, val) \
	writel(val, (priv)->mem_info.base + (offset))

/**
 * wb_inp32 - Read 32-bit value from wb register
 * @priv: wb private data structure
 * @offset: Register offset from base address
 *
 * Returns: 32-bit value read from the specified register
 */
#define wb_inp32(priv, offset) \
		readl((priv)->mem_info.base + (offset))

/**
 * wb_READ_POLL_TIMEOUT - Poll register until condition is met or timeout
 * @priv: wb private data structure
 * @offset: Register offset from base address
 * @val: Variable to store the read value
 * @cond: Condition to wait for
 * @delay_us: Delay between polls in microseconds
 * @timeout_us: Total timeout in microseconds
 *
 * Returns: 0 on success, -ETIMEDOUT on timeout
 */
#define WB_READ_POLL_TIMEOUT(priv, offset, val, cond, delay_us, timeout_us) \
		readl_poll_timeout((priv)->mem_info.base + (offset), \
			(val), (cond), (delay_us), (timeout_us))

#endif /* _WB_LOG_H_ */
