/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#ifndef __PM_COMM_H__
#define __PM_COMM_H__

#include <soc/xring/vote_mng.h>
#include <dt-bindings/xring/platform-specific/vote_mng_define.h>

struct vote_mng_ptr {
	struct vote_mng *xctrl_shmem;
	struct vote_mng *lpctrl_shmem;
};

extern struct vote_mng_ptr g_vote_mng_ptr;

struct x_s2idle_ops {
	struct list_head node;
	int (*suspend)(void);
	void (*resume)(void);
};

#if IS_ENABLED(CONFIG_XRING_SYS_PM_S2IDLE)
void register_s2idle_ops(struct x_s2idle_ops *ops);
void unregister_s2idle_ops(struct x_s2idle_ops *ops);
bool xr_sys_pm_s2idle_enter(void);
void xr_sys_pm_s2idle_exit(void);
#else
static inline void register_s2idle_ops(struct x_s2idle_ops *ops) { }
static inline void unregister_s2idle_ops(struct x_s2idle_ops *ops) { }
static inline bool xr_sys_pm_s2idle_enter(void) { return true; }
static inline void xr_sys_pm_s2idle_exit(void) { }
#endif

unsigned long sys_state_reg_read(unsigned long addr);
void sys_state_reg_write(unsigned long addr, unsigned long val);

#if IS_ENABLED(CONFIG_XRING_VOTE_MNG)
void sys_state_votemng_xctrl_shmem(int flag);
void sys_state_votemng_lpctrl_shmem(int flag);
#else
static inline void sys_state_votemng_xctrl_shmem(unsigned int voter) { }
static inline void sys_state_votemng_lpctrl_shmem(unsigned int voter) { }
#endif
#endif
