/* SPDX-License-Identifier: GPL-2.0 */
/*
 * X-Ring Fault-Ahead Feature.
 *
 * Copyright (C) 2026 XiaoMi, Inc.
 *
 */

#ifndef __LINUX_XRING_FAULT_AHEAD_H
#define __LINUX_XRING_FAULT_AHEAD_H

#include <linux/proc_fs.h>
#include <linux/seq_file.h>

enum {
	FA_LOG_ERR = 0,
	FA_LOG_INFO,
	FA_LOG_DEBUG,
};

extern int fa_log_level;

#define fa_print(level, fmt, ...)					\
	do {								\
		if (fa_log_level >= (level)) {			\
			if ((level) == FA_LOG_ERR)				\
				pr_err("[FA-ERROR]%s: "			\
					fmt, __func__, ##__VA_ARGS__);	\
			else						\
				pr_info("[FA-INFO]%s: "			\
					fmt, __func__, ##__VA_ARGS__);	\
		}							\
	} while (0)

#ifdef CONFIG_XRING_FAULT_AHEAD
int __init fault_ahead_init(void);
void __exit fault_ahead_exit(void);
#else
static inline int __init fault_ahead_init(void) { return 0; }
static inline void __exit fault_ahead_exit(void) {}
#endif

#endif /* __LINUX_XRING_FAULT_AHEAD_H */
