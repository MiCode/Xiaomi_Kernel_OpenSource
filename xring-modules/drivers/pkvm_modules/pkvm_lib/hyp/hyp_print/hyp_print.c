// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 * Description: EL2 SMC print module
 * Create time: 2026-2-5
 */
#include <asm/kvm_pkvm_module.h>
#include <hyp_print.h>
#include <pkvm_ops.h>
#include <soc/xring/hyp_print.h>
#include <soc/xring/pkvm_spinlock.h>
#include <soc/xring/pkvm_lib_hwspinlock.h>
#include <dt-bindings/xring/platform-specific/hwlock/ap_spin_lock_id.h>

static struct hyp_spinlock output_lock = SPINLOCK_INIT;

static inline bool hwlock_get(void)
{
	int retry = 0;

	while (retry < MAX_HWLOCK_RETRY) {
		if (!xr_hwlock_trylock(AP_LPIS_SPIN_LOCK_ID_1_1))
			return true;
		cpu_relax();
		retry++;
	}

	return false;
}

void hyp_prints(const char *s)
{
	bool hwlock_flag = false;

	hyp_spin_lock(&output_lock);
	hwlock_flag = hwlock_get();
	pkvm_lib_ops->puts(s);
	if (hwlock_flag)
		xr_hwlock_unlock(AP_LPIS_SPIN_LOCK_ID_1_1);
	hyp_spin_unlock(&output_lock);
}

void hyp_printx64(u64 x)
{
	bool hwlock_flag = false;

	hyp_spin_lock(&output_lock);
	hwlock_flag = hwlock_get();
	pkvm_lib_ops->putx64(x);
	if (hwlock_flag)
		xr_hwlock_unlock(AP_LPIS_SPIN_LOCK_ID_1_1);
	hyp_spin_unlock(&output_lock);
}

void hyp_prints_no_hwlock(const char *s)
{
	hyp_spin_lock(&output_lock);
	pkvm_lib_ops->puts(s);
	hyp_spin_unlock(&output_lock);
}
