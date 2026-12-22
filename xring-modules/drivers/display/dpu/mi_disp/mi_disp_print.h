/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (c) 2023, The Linux Foundation. All rights reserved.
 * Copyright (c) 2023 XiaoMi, Inc. All rights reserved.
 */

#ifndef _MI_DISP_PRINT_H_
#define _MI_DISP_PRINT_H_

#include <linux/compiler.h>
#include <linux/printk.h>

#include "mi_disp_config.h"

enum backlight_log_mask {
	BACKLIGHT_LOG_NONE = 0,
	BACKLIGHT_LOG_ENABLE = BIT(0),
	BACKLIGHT_LOG_DUMP_STACK = BIT(1),
	BACKLIGHT_LOG_MIX
};

static inline bool is_enable_debug_log(void) { return false; }
static inline u32 mi_get_backlight_log_mask(void) { return 0; }

#if MI_DISP_PRINT_ENABLE
#define DISP_NAME    "mi_disp"

__printf(2, 3)
void mi_disp_printk(const char *level, const char *format, ...);
__printf(1, 2)
void mi_disp_dbg(const char *format, ...);
__printf(2, 3)
void mi_disp_printk_utc(const char *level, const char *format, ...);
__printf(1, 2)
void mi_disp_dbg_utc(const char *format, ...);
__printf(2, 3)
void mi_disp_local_time_printk(const char *level, const char *format, ...);
__printf(1, 2)
void mi_disp_local_time_dbg(const char *format, ...);

#define DISP_WARN(fmt, ...)     \
		mi_disp_printk(KERN_WARNING, "[W]" fmt, ##__VA_ARGS__)

#define DISP_INFO(fmt, ...)     \
		mi_disp_printk(KERN_INFO, "[I]" fmt, ##__VA_ARGS__)

#define DISP_ERROR(fmt, ...)    \
		mi_disp_printk(KERN_ERR, "[E]" fmt, ##__VA_ARGS__)

#define DISP_DEBUG(fmt, ...)    \
		pr_debug("[D]" fmt, ##__VA_ARGS__)

#define DISP_UTC_WARN(fmt, ...)   \
		mi_disp_printk_utc(KERN_WARNING, "[W]" fmt, ##__VA_ARGS__)
#define DISP_UTC_INFO(fmt, ...)   \
		mi_disp_printk_utc(KERN_INFO, "[I]" fmt, ##__VA_ARGS__)
#define DISP_UTC_ERROR(fmt, ...)  \
		mi_disp_printk_utc(KERN_ERR, "[E]" fmt, ##__VA_ARGS__)
#define DISP_UTC_DEBUG(fmt, ...)  \
		pr_debug("[D]" fmt, ##__VA_ARGS__)
#define DISP_TIME_WARN(fmt, ...)   \
		mi_disp_local_time_printk(KERN_WARNING, "[W]" fmt, ##__VA_ARGS__)
#define DISP_TIME_INFO(fmt, ...)   \
		mi_disp_local_time_printk(KERN_INFO, "[I]" fmt, ##__VA_ARGS__)
#define DISP_TIME_ERROR(fmt, ...)  \
		mi_disp_local_time_printk(KERN_ERR, "[E]" fmt, ##__VA_ARGS__)
#define DISP_TIME_DEBUG(fmt, ...)  \
		pr_debug("[D]" fmt, ##__VA_ARGS__)
#else /* !MI_DISP_PRINT_ENABLE */
#define DISP_WARN(fmt, ...)     \
		pr_warn(fmt, ##__VA_ARGS__)
#define DISP_INFO(fmt, ...)     \
		pr_info(fmt, ##__VA_ARGS__)
#define DISP_ERROR(fmt, ...)    \
		pr_err(fmt, ##__VA_ARGS__)
#define DISP_DEBUG(fmt, ...)    \
		pr_debug(fmt, ##__VA_ARGS__)
#define DISP_UTC_WARN(fmt, ...)   \
		pr_warn(fmt, ##__VA_ARGS__)
#define DISP_UTC_INFO(fmt, ...)   \
		pr_info(fmt, ##__VA_ARGS__)
#define DISP_UTC_ERROR(fmt, ...)  \
		pr_err(fmt, ##__VA_ARGS__)
#define DISP_UTC_DEBUG(fmt, ...)  \
		DISP_DEBUG(fmt, ##__VA_ARGS__)
#define DISP_TIME_WARN(fmt, ...)   \
		pr_warn(fmt, ##__VA_ARGS__)
#define DISP_TIME_INFO(fmt, ...)   \
		pr_info(fmt, ##__VA_ARGS__)
#define DISP_TIME_ERROR(fmt, ...)  \
		pr_err(fmt, ##__VA_ARGS__)
#define DISP_TIME_DEBUG(fmt, ...)  \
		pr_debug(fmt, ##__VA_ARGS__)
#endif


#endif /* _MI_DISP_PRINT_H_ */
