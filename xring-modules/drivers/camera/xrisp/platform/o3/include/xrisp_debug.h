/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#ifndef XRISP_DEBUG_H
#define XRISP_DEBUG_H

#include <linux/debugfs.h>
#include <linux/ktime.h>
#include "xrisp_log.h"

#define XRISP_DEBUG
#define XRISP_TIME_DEBUG

#ifdef XRISP_DEBUG
/* define module debug macro*/
#define CAM_BUF_DEBUG
#define CAM_RPROC_DEBUG
#define CAM_CLK_DEBUG
#endif /* XRISP_DEBUG */

/* XRISP_TIMEUSE_DEBUG */
#define ISP_POWER_ON_TIME_MAX	 600000
#define ISP_RPROC_ALLOC_TIME_MAX 40000
#ifdef XRISP_TIME_DEBUG
#define KTIME_DEBUG_DEFINE_START()                                                       \
	ktime_t start, duration_us;                                                      \
	start = ktime_get()

#define KTIME_DEBUG_TIMEOUT_CHECK(timeout_us)                                            \
	do {                                                                             \
		duration_us = ktime_us_delta(ktime_get(), start);                        \
		if (duration_us >= timeout_us)                                           \
			XRISP_PR_WARN("timeout, use %lld us\n", duration_us);           \
	} while (0)
#else
#define KTIME_DEBUG_DEFINE_START()
#define KTIME_DEBUG_TIMEOUT_CHECK(timeout_us)
#endif

int xrisp_mem_misc_init(void);
void xrisp_mem_misc_exit(void);

#endif /* XRISP_DEBUG_H */
