/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */
#ifndef __XCTRL_DDR_SYNC_H__
#define __XCTRL_DDR_SYNC_H__

#if IS_ENABLED(CONFIG_XRING_XCTRL_DDR_SYNC)
int xctrl_ddr_sync(void);
#else
static inline int xctrl_ddr_sync(void) { return 0; }
#endif

#endif
