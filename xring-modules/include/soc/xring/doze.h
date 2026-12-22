/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */
#ifndef __DOZE_H__
#define __DOZE_H__

#include <dt-bindings/xring/common/pm/include/sys_doze.h>

/* vote interface */
#if IS_ENABLED(CONFIG_XRING_DOZE)
int sys_state_doz2nor_unvote(unsigned int voter);
int sys_state_doz2nor_vote(unsigned int voter);
#else
static inline int sys_state_doz2nor_unvote(unsigned int voter) { return 0; }
static inline int sys_state_doz2nor_vote(unsigned int voter) { return 0; }
#endif
#endif /* __DOZE_H__ */
