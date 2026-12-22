/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#ifndef __DDR_DEVFREQ_INTERNAL_H__
#define __DDR_DEVFREQ_INTERNAL_H__

#if IS_ENABLED(CONFIG_XRING_DDR_DEVFREQ)
int ddr_devfreq_init(void);
void ddr_devfreq_exit(void);
#else
static inline int ddr_devfreq_init(void) { return 0; }
static inline void ddr_devfreq_exit(void) { }
#endif

#endif
