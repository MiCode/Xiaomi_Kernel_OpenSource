/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#ifndef __DDR_INFO_INTERNAL_H__
#define __DDR_INFO_INTERNAL_H__

#if IS_ENABLED(CONFIG_XRING_DDR_INFO)
int ddr_info_init(void);
void ddr_info_exit(void);
#else
static inline int ddr_info_init(void) { return 0; }
static inline void ddr_info_exit(void) { }
#endif

#endif
