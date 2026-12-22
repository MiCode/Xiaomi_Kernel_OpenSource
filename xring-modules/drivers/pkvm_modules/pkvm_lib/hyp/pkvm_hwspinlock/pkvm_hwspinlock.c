// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 * Description: Multi-core protection using hardware resource locks
 * Create time: 2026-2-5
 * Author: AP-Driver
 */

#include <asm/alternative-macros.h>
#include <asm/barrier.h>
#include <asm/kvm_mmu.h>
#include <asm/kvm_pkvm_module.h>
#include <asm/io.h>
#include <pkvm_ops.h>
#include <hyp_print.h>
#include <pkvm_hwspinlock.h>
#include <dt-bindings/xring/platform-specific/fcm_acpu_address_map.h>
#include <dt-bindings/xring/platform-specific/hwlock/ap_spin_lock_id.h>
#include <soc/xring/pkvm_lib_hwspinlock.h>

static unsigned long peri_spinlock_addr;
static unsigned long lpis_spinlock_addr;

static inline unsigned int __hyp_readw_mb(void *ioaddr)
{
	unsigned int val;

	asm volatile("dmb ishld\n\tldr %w0, [%1]\n\tdmb ishst"
		     : "=r" (val)
		     : "r" (ioaddr)
		     : "memory");

	return val;
}

static inline void __hyp_writew_mb(unsigned int val, void *ioaddr)
{
	asm volatile("dmb ish\n\tstr %w0, [%1]\n\tdmb ish"
		     : : "r" (val), "r" (ioaddr)
		     : "memory");
}

static inline u32 xr_readl_hwlock(unsigned long addr)
{
	return __hyp_readw_mb((void *)addr);
}

static inline void xr_writel_hwlock(unsigned long val, unsigned long addr)
{
	__hyp_writew_mb(val, (void *)addr);
}

s32 xr_hwlock_trylock(u16 lockid)
{
	unsigned long long lock_owner = 0ULL;
	unsigned long long lock_owner_h = 0ULL;
	unsigned long long lock_owner_l = 0;
	unsigned long lock_addr = 0;
	unsigned long base_addr = 0;
	bool locked = false;

	if (lockid >= (AP_LPIS_SPIN_LOCK_MAX + AP_PERI_SPIN_LOCK_MAX))
		return -EFAULT;

	if (lockid >= AP_PERI_SPIN_LOCK_MAX) {
		lockid -= AP_PERI_SPIN_LOCK_MAX;
		base_addr = lpis_spinlock_addr;
	} else {
		base_addr = peri_spinlock_addr;
	}
	lock_addr = base_addr + LOCK_REQ_ADDRESS(lockid);

	xr_writel_hwlock((LOCK_REQ_BIT(lockid) | AP_SPIN_LOCK_MASTER_ACPU_XHEE), lock_addr);
	lock_owner_h = xr_readl_hwlock(lock_addr + LOCK_MID_H_ADDRESS);
	lock_owner_l = xr_readl_hwlock(lock_addr + LOCK_MID_L_ADDRESS);

	lock_owner = (lock_owner_h << SHIFT_32) | lock_owner_l;
	/* if equal, we have the lock, otherwise
	 * someone else has it.
	 */
	locked = (lock_owner & MID_REQ_MASK(lockid)) == MID_REQ_BIT(AP_SPIN_LOCK_MASTER_ACPU_XHEE, lockid);
	if (!locked)
		return -EFAULT;

	return 0;
}

s32 xr_hwlock_unlock(u16 lockid)
{
	unsigned long lock_addr = 0;
	unsigned long base_addr = 0;

	if (lockid >= (AP_LPIS_SPIN_LOCK_MAX + AP_PERI_SPIN_LOCK_MAX))
		return -EFAULT;

	if (lockid >= AP_PERI_SPIN_LOCK_MAX) {
		lockid -= AP_PERI_SPIN_LOCK_MAX;
		base_addr = lpis_spinlock_addr;
	} else {
		base_addr = peri_spinlock_addr;
	}
	lock_addr = base_addr + LOCK_REQ_ADDRESS(lockid);

	xr_writel_hwlock(LOCK_CLR_BIT(lockid) | AP_SPIN_LOCK_MASTER_ACPU_XHEE, lock_addr);

	return 0;
}

s32 pkvm_hwspinlock_init(void)
{
	int ret = 0;

	ret = pkvm_lib_ops->create_private_mapping(ACPU_LPIS_SPINLOCK, ACPU_LPIS_SPINLOCK_SIZE,
		PAGE_HYP_DEVICE, &lpis_spinlock_addr);
	if (ret) {
		ret = -ENOMEM;
		hyp_prints_no_hwlock("hyp pkvm hwspinlock init fail!\n");
		goto out;
	}

	ret = pkvm_lib_ops->create_private_mapping(ACPU_PERI_SPINLOCK, ACPU_PERI_SPINLOCK_SIZE,
		PAGE_HYP_DEVICE, &peri_spinlock_addr);
	if (ret) {
		ret = -ENOMEM;
		hyp_prints_no_hwlock("hyp pkvm hwspinlock init fail!\n");
		goto out;
	}

	hyp_prints_no_hwlock("hyp pkvm hwspinlock init success!\n");

out:
	return ret;
}
