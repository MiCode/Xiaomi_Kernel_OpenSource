/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#ifndef __DDR_VOTE_DEV_INTERNAL_H__
#define __DDR_VOTE_DEV_INTERNAL_H__

#if IS_ENABLED(CONFIG_XRING_DDR_VOTE_DEV)
int ddr_vote_init(void);
void ddr_vote_exit(void);
#else
static inline int ddr_vote_init(void) { return 0; }
static inline void ddr_vote_exit(void) { }
#endif

#endif
