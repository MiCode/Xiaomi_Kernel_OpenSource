/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 */

#ifndef __DOMAIN_H__
#define __DOMAIN_H__

#include <linux/ktime.h>

DECLARE_PER_CPU(ktime_t, domain_cpu_predict);

extern int domain_idle_gov_init(void);
extern void domain_idle_gov_exit(void);

#endif
