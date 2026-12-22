/* SPDX-License-Identifier: GPL-2.0-or-later
 *
 * Copyright (C) 2026 XiaoMi, Inc.
 * Description: pkvm lib hwspinlock head file
 * Create time: 2026-2-5
 */
#ifndef __PKVM_LIB_HWSPINLOCK_H__
#define __PKVM_LIB_HWSPINLOCK_H__

#include <asm/kvm_pkvm_module.h>

#define MAX_HWLOCK_RETRY     10000

s32 xr_hwlock_trylock(u16 lockid);
s32 xr_hwlock_unlock(u16 lockid);

#endif
