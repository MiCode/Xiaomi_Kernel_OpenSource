/* SPDX-License-Identifier: GPL-2.0-or-later
 *
 * Copyright (C) 2026 XiaoMi, Inc.
 * Description: EL2 pKVM print interface definition
 * Create time: 2026-2-6
 */
#ifndef __PKVM_HYP_PRINT_H
#define __PKVM_HYP_PRINT_H

#include <asm/kvm_pkvm_module.h>

#define LOG_LEVEL_NONE     0
#define LOG_LEVEL_ERROR    10
#define LOG_LEVEL_NOTICE   20
#define LOG_LEVEL_INFO     30

#define LOG_MARKER_ERROR   "\xa"  /* 10 */
#define LOG_MARKER_NOTICE  "\x14" /* 20 */
#define LOG_MARKER_INFO    "\x1e" /* 30 */

#ifndef __printflike
#define __printflike(fmtarg, firstvararg) \
	__attribute__((__format__(__printf__, fmtarg, firstvararg)))
#endif

void hyp_prints(const char *s);
void hyp_printx64(u64 x);
void hyp_printf(const char *fmt, ...);

void hyp_pr_log(const char *fmt, ...) __printflike(1, 2);

#define hyp_no_log(fmt, ...)                            \
	do {                                        \
		if (false) {                        \
			hyp_pr_log(fmt, ##__VA_ARGS__); \
		}                                   \
	} while (false)

#ifndef LOG_TAG
#define LOG_TAG "notag"
#endif

#if CONFIG_LOG_LEVEL >= LOG_LEVEL_ERROR
#define hyp_pr_err(...) hyp_pr_log(LOG_MARKER_ERROR "[" LOG_TAG "]: " __VA_ARGS__)
#else
#define hyp_pr_err(...) hyp_no_log(LOG_MARKER_ERROR __VA_ARGS__)
#endif

#if CONFIG_LOG_LEVEL >= LOG_LEVEL_NOTICE
#define hyp_pr_notice(...) hyp_pr_log(LOG_MARKER_NOTICE "[" LOG_TAG "]: " __VA_ARGS__)
#else
#define hyp_pr_notice(...) hyp_no_log(LOG_MARKER_NOTICE __VA_ARGS__)
#endif

#if CONFIG_LOG_LEVEL >= LOG_LEVEL_INFO
#define hyp_pr_info(...) hyp_pr_log(LOG_MARKER_INFO "[" LOG_TAG "]: " __VA_ARGS__)
#else
#define hyp_pr_info(...) hyp_no_log(LOG_MARKER_INFO __VA_ARGS__)
#endif

#endif
