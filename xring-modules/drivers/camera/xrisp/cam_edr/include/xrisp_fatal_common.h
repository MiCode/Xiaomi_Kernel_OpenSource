/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#ifndef __XRING_EDR_FATAL_H__
#define __XRING_EDR_FATAL_H__

extern int fatal_count;
extern int wdt_irq;

void xring_fatal_monitor_enable(void);
void xring_fatal_monitor_disable(void);

#endif
